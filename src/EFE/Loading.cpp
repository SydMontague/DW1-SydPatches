#include "Loading.hpp"
#include "../EFE.hpp"
#include "../Helper.hpp"
#include "../extern/libgs.hpp"
#include "Control.hpp"

namespace
{
    constexpr int32_t FIRST_FILE_ID = 256;
    constexpr int32_t LAST_FILE_ID  = 633; // Admission limit, not the number of authored files.
    constexpr int32_t FILE_SIZE     = 10 * 2048;
    constexpr int32_t CLUT_X        = 128;
    constexpr int32_t CLUT_Y        = 488;

    enum class RequestStatus : int8_t
    {
        BUSY            = 1,
        COMPLETE        = 0,
        NO_SLOT         = -1,
        NO_TEXTURE_PAGE = -2,
        WRONG_FILE_ID   = -3,
        INVALID_FILE_ID = -4,
        NO_MODEL        = -5,
    };

    struct Header
    {
        int32_t runOffset;
        int32_t setupOffset;
        int32_t uvOffset;
        int32_t sectionOffset;
        int32_t subEffectOffset;
        int32_t modelOffset;
        int32_t retainedEndOffset;
        int32_t textureOffset;
        int32_t unknown32;
        int32_t textureEndOffset;
        int32_t unknown40;
        int32_t subEffectCount;
        int32_t fileId;
    };

    static_assert(sizeof(Header) == 52 && __builtin_offsetof(Header, fileId) == 48);

    enum class Phase : uint16_t
    {
        IDLE,
        READING,
        INITIALIZE,
        SCRIPT,
    };

    struct Request
    {
        const int16_t* moves;
        int16_t* effectIds;
        int8_t* status;
        ModelComponent* model;
        int16_t slotIndex;
        Phase phase;

        void publishError(RequestStatus reason) const;
    };

    // The caller waits for the whole batch while Files advances it across callbacks.
    Request currentRequest;

    void Request::publishError(RequestStatus reason) const
    {
        // Vanilla leaves unfinished outputs untouched, but callers read every slot even on failure.
        // Mark only the remaining moves as missing before the caller stops waiting.
        auto* input  = moves;
        auto* output = effectIds;
        while (*input++ >= 0)
            *output++ = -1;
        *status = static_cast<int8_t>(reason);
    }

    bool rejectSetup(Request& request, RequestStatus reason)
    {
        releaseEFEModel(*request.model);
        request.phase = Phase::IDLE;
        request.publishError(reason);
        return false;
    }

    uint8_t* getSection(uint8_t* data, int32_t begin, int32_t end)
    {
        if (begin == end) return nullptr;
        return data + sizeof(Header) + begin;
    }

    bool setupLoadedFile(void* parameter);

    bool handleLoadedFile(void* parameter)
    {
        setFileReadCallback2(setupLoadedFile, parameter);
        return false;
    }

    [[gnu::optimize("Os")]]
    void loadNextFile(Request& request)
    {
        const int32_t id = *request.moves;
        if (id < 0) {
            *request.status = static_cast<int8_t>(RequestStatus::COMPLETE);
            return;
        }
        if (id < FIRST_FILE_ID || id > LAST_FILE_ID) {
            request.publishError(RequestStatus::INVALID_FILE_ID);
            return;
        }
        const auto available = findFreeEFEModel();
        if (!available.has_value()) {
            request.publishError(RequestStatus::NO_MODEL);
            return;
        }
        request.model           = *available;
        request.model->useCount = id;
        request.model->mmdPtr   = EFE_FILE_CURSOR;
        addFileReadRequest("", EFE_FILE_CURSOR, nullptr, handleLoadedFile, &request, getEFEDATEntry(id), FILE_SIZE);
        request.phase = Phase::READING;
    }

    // Inline the setup stages into the Files callback to share its stack frame and keep the searches compact.
    [[gnu::always_inline]]
    inline bool prepareFile(Request& request)
    {
        auto& model        = *request.model;
        auto* data         = model.mmdPtr;
        const auto& header = *reinterpret_cast<const Header*>(data);
        auto* texture      = getSection(data, header.textureOffset, header.textureEndOffset);
        model.modelPtr = reinterpret_cast<TMDModel*>(getSection(data, header.modelOffset, header.retainedEndOffset));
        if (texture != nullptr) {
            const auto freePage = findIndex(EFE_MODEL_TAKEN, 0);
            if (!freePage.has_value()) return rejectSetup(request, RequestStatus::NO_TEXTURE_PAGE);
            const auto page       = *freePage;
            EFE_MODEL_TAKEN[page] = 1;
            model.pixelPage       = getTPage(0, 0, 576, 256) + page / 8;
            model.clutPage        = getClut(CLUT_X + page / 4 * 16, CLUT_Y + page % 4 * 6);
            model.pixelOffsetX    = 0;
            model.pixelOffsetY    = page % 8 * 32;
            model.modelId         = page;
            uploadModelTexture(reinterpret_cast<uint32_t*>(texture), &model);
        }
        if (model.modelPtr != nullptr) {
            libgs_GsMapModelingData(&model.modelPtr->flags);
            updateTMDTextureData(model.modelPtr,
                                 model.pixelPage,
                                 model.pixelOffsetX,
                                 model.pixelOffsetY,
                                 model.clutPage - getClut(CLUT_X, CLUT_Y));
        }
        if (header.fileId != *request.moves) return rejectSetup(request, RequestStatus::WRONG_FILE_ID);

        EFE_LOAD_STATE  = -1;
        const auto slot = findIndex(EFE_LOADED_MOVE_DATA, -1);
        if (!slot.has_value()) return rejectSetup(request, RequestStatus::NO_SLOT);
        request.slotIndex = *slot;
        request.phase     = Phase::INITIALIZE;
        return true;
    }

    [[gnu::always_inline]]
    inline bool initializeSlot(Request& request)
    {
        auto& model        = *request.model;
        auto* data         = model.mmdPtr;
        const auto& header = *reinterpret_cast<const Header*>(data);
        auto& slot         = EFE_SLOT_BASE[request.slotIndex];
        EFE_CURRENT_SLOT   = &slot;
        slot.model         = &model;
        auto* base         = data + sizeof(Header);
        EFE_FILE_CURSOR += header.retainedEndOffset + sizeof(Header);
        slot.activeFile     = base;
        slot.uvCount        = model.modelPtr == nullptr ? 0 : model.modelPtr->objectCount;
        slot.subEffectCount = header.subEffectCount;
        slot.subEffects     = reinterpret_cast<EFESubEffect*>(base + header.subEffectOffset);
        for (int32_t i = 0; i < header.subEffectCount; ++i)
            slot.subEffects[i].tickInstruction = nullptr;
        if (slot.uvCount != 0) {
            slot.uvRecords = reinterpret_cast<EFELoading::UVAnimation*>(base + header.uvOffset);
            for (int32_t i = 0; i < slot.uvCount; ++i) {
                auto& uv        = slot.uvRecords[i];
                uv.unk0         = 0;
                uv.numKeyframes = 0;
            }
        }
        slot.fileId             = header.fileId;
        slot.runInstruction     = reinterpret_cast<int16_t*>(base + header.runOffset);
        slot.setupInstruction   = reinterpret_cast<int16_t*>(base + header.setupOffset);
        slot.headerSection      = base + header.sectionOffset;
        EFE_INSTANCE_BASE       = nullptr;
        EFE_SCRIPT_BASE         = slot.activeFile;
        EFE_CURRENT_SUBEFFECT   = slot.subEffects;
        EFE_SCRIPT_RESULT       = -1;
        EFE_INSTRUCTION_POINTER = slot.setupInstruction;
        EFE_DATA_STACK          = EFE_SCRIPT_MEM1_DATA;
        EFE_RETURN_STACK        = EFE_RETURN_STACK_BASE;
        EFEControl::pushReturn(static_cast<int16_t*>(nullptr));
        request.phase = Phase::SCRIPT;
        return true;
    }

    [[gnu::always_inline]]
    inline bool runSetupScript(Request& request)
    {
        // Setup runs at most four commands per callback. Keep the instruction pointer and stacks between slices.
        EFE_CURRENT_SLOT = &EFE_SLOT_BASE[request.slotIndex];
        for (int32_t i = 0; i < 4; ++i) {
            EFE_CURRENT_OPCODE = EFEHelpers::getWord(0);
            EFE_dispatchOpcode(EFE_CURRENT_OPCODE & 0xFF);
            if (EFE_INSTRUCTION_POINTER != nullptr) continue;

            auto* sub = EFE_CURRENT_SUBEFFECT;
            if (sub->instance->frame == -1) sub->tickInstruction = nullptr;
            const auto result                       = EFE_SCRIPT_RESULT;
            EFE_LOADED_MOVE_DATA[request.slotIndex] = result >= -1 ? EFE_CURRENT_SLOT->fileId : result;
            *request.effectIds++                    = request.slotIndex;
            ++request.moves;
            request.phase = Phase::IDLE;
            loadNextFile(request);
            return false;
        }
        return true;
    }

    // Files calls this after the read completes, then once per tick while it returns true.
    [[gnu::optimize("Os")]]
    bool setupLoadedFile(void* parameter)
    {
        auto& request = *static_cast<Request*>(parameter);
        switch (request.phase) {
            case Phase::READING: return prepareFile(request);
            case Phase::INITIALIZE: return initializeSlot(request);
            case Phase::SCRIPT: return runSetupScript(request);
            default: return false;
        }
    }
} // namespace

extern "C"
{
    void EFE_ENTRY(loadMoveEFE)(const int16_t* moves, int16_t* effectIds, int8_t* status)
    {
        if constexpr (EFE_ARENA) EFE_downloadSomeImage();

        currentRequest = {.moves = moves, .effectIds = effectIds, .status = status};
        *status        = static_cast<int8_t>(RequestStatus::BUSY);
        loadNextFile(currentRequest);
    }

    bool EFE_isSetupScriptActive()
    {
        return currentRequest.phase == Phase::SCRIPT;
    }

    [[gnu::optimize("Os")]]
    void EFE_finishLoading()
    {
        while (currentRequest.phase != Phase::IDLE)
            tickFileReadQueue();
    }
}
