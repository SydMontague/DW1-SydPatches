#!/bin/bash
set -euo pipefail
source "$(dirname "$0")/../tools/build-env.sh"
require_tool "$MIPS_CXX"

cd "$(dirname "$0")"
mkdir -p ../compiled/

# TODO: evaluate -flto

# Flags explanation:
# -O3                               -> highest optimization level
# -std=c++23                        -> use C++23
# -T linker.ld                      -> custom linker script, merged .bss into .data section
# -mabi=32                          -> 32 bit ABI
# -march=r3000                      -> target R3000 CPU, used in PSX
# -r                                -> relocateable output/partial linking
# -mel                              -> little endian
# -nostdlib                         -> don't use stdlib, since we don't have one on PSX
# -mexplicit-relocs                 -> use explicit relocations, required by -mno-gpopt
# -mno-shared                       -> don't use position independent code, might be useless?
# -fno-zero-initialized-in-bss      -> prevent the use of GP relative memory and memory sections that are not inserted
# -mno-gpopt                        -> same as above
# -fno-inline-functions             -> disable automatic inlining of functions, to save space and guarantee the symbols
# -fno-inline-small-functions          use 'inline' or 'constexpr' keywords to mark functions for explicit inline
# -msoft-float                      -> we don't have a floating point unit, will cause linking errors when using floats
# -fno-exceptions                   -> we don't have exceptions
# -mno-check-zero-division          -> don't emit trap instructions, saves space
# -Wno-builtin-declaration-mismatch -> don't warn about custom implemented standard functions
# -fno-use-cxa-atexit               -> don't use __cxa_atexit(), we don't have it and never properly exit on PS1
FLAGS="-O3 -std=c++23 -T linker.ld -mabi=32 -march=r3000 -r -mel -nostdlib -mexplicit-relocs -mno-shared -fno-zero-initialized-in-bss -mno-gpopt -fno-inline-functions -msoft-float -fno-inline-small-functions -fno-exceptions -mno-check-zero-division -Wno-builtin-declaration-mismatch -fno-use-cxa-atexit"

"$MIPS_CXX" UIElements.cpp -o ../compiled/utils.lib $FLAGS
"$MIPS_CXX" Font.cpp Font5px.cpp Font7px.cpp -o ../compiled/font.lib $FLAGS
"$MIPS_CXX" CustomUI.cpp -o ../compiled/CustomUI.lib $FLAGS
"$MIPS_CXX" GameData.cpp -o ../compiled/GameData.lib $FLAGS
"$MIPS_CXX" MapData.cpp -o ../compiled/MapData.lib $FLAGS
"$MIPS_CXX" MusicNameList.cpp -o ../compiled/MusicNameList.lib $FLAGS

"$MIPS_CXX" ItemSprite.cpp UIBox.cpp BuffModel.cpp ThrownItem.cpp Pause.cpp Input.cpp dw1.cpp GameTime.cpp InventoryUI.cpp Timestamp.cpp FixedNumbers.cpp Fade.cpp GameObjects.cpp Helper.cpp NPCEntity.cpp Entity.cpp Tamer.cpp Effects.cpp HealingParticles.cpp CloudFX.cpp ParticleFX.cpp EntityParticleFX.cpp MeramonShake.cpp -o ../compiled/Cave1.lib $FLAGS
"$MIPS_CXX" NinjamonEffect.cpp MapName.cpp Map.cpp Model.cpp ItemEffects.cpp ItemFunctions.cpp GameMenu.cpp PlayerMenu.cpp StatsView.cpp TechView.cpp PlayerInfoView.cpp PlayerChartView.cpp PlayerMedalView.cpp PlayerCardView.cpp -o ../compiled/Cave2.lib $FLAGS
"$MIPS_CXX" MenuTab.cpp ConditionBubble.cpp VanillaText.cpp Fishing.cpp Matrix.cpp Utils.cpp Files.cpp EFE.cpp MapObjects.cpp Partner.cpp DOOA/DOOA.cpp CombatCommon.cpp Inventory.cpp Sound.cpp Math.cpp Camera.cpp Battle.cpp Tournament.cpp DigimonData.cpp Transformation.cpp Evolution.cpp DigimonMenu.cpp -o ../compiled/Cave3.lib $FLAGS
"$MIPS_CXX" Butterfly.cpp -o ../compiled/Cave4.lib $FLAGS
"$MIPS_CXX" NewGameScript.cpp Naming.cpp Jukebox.cpp BirdraTransport.cpp MojyaTrade.cpp ItemKeeper.cpp CardShop.cpp Textbox.cpp AtlasFont.cpp Main.cpp BattleEndBox.cpp VS/Intro.cpp VS/InitVS.cpp VS/DigimonAI.cpp VS/TimeoutWindow.cpp VS/SelectDigimon.cpp VS/SelectMapMode.cpp ItemMenu.cpp MonochromonMoodBubble.cpp Misc.cpp RecycleShop.cpp BitsBox.cpp ItemMenuAmountBox.cpp SingleCardConfirmMenu.cpp ItemDescriptionBox.cpp Script.cpp GameState.cpp VanillaTextbox.cpp ScriptEngine.cpp -o ../compiled/Cave5.lib $FLAGS
"$MIPS_CXX" DebugMenu.cpp -o ../compiled/Cave6.lib $FLAGS
"$MIPS_CXX" \
    KAR/CurlingAimScroll.cpp \
    KAR/CurlingAiming.cpp \
    KAR/CurlingBounce.cpp \
    KAR/CurlingCollision.cpp \
    KAR/CurlingCollisionFlow.cpp \
    KAR/CurlingGeometry.cpp \
    KAR/CurlingHints.cpp \
    KAR/CurlingHud.cpp \
    KAR/CurlingMatch.cpp \
    KAR/CurlingMatchState.cpp \
    KAR/CurlingMovement.cpp \
    KAR/CurlingOpponent.cpp \
    KAR/CurlingOpponentShot.cpp \
    KAR/CurlingPhysics.cpp \
    KAR/CurlingRender.cpp \
    KAR/CurlingRingMarkers.cpp \
    KAR/CurlingScoring.cpp \
    KAR/CurlingWalls.cpp \
    -o ../compiled/KAR.lib $FLAGS

"$MIPS_CXX" MOV/Movie.cpp -o ../compiled/MOV.lib $FLAGS

"$MIPS_CXX" VS/StartFighterMove.cpp -o ../compiled/VSStartFighterMove.lib $FLAGS

# Native operand entries are emitted into their owning overlay.
"$MIPS_CXX" BTL/EFEOperands.cpp -o ../compiled/BTLEFEOperands.lib $FLAGS
"$MIPS_CXX" BTL/EFEIndexedOperand.cpp -o ../compiled/BTLEFEIndexedOperand.lib $FLAGS
"$MIPS_CXX" BTL/EFEAddressOperand.cpp -o ../compiled/BTLEFEAddressOperand.lib $FLAGS
"$MIPS_CXX" STD/EFEOperands.cpp -o ../compiled/STDEFEOperands.lib $FLAGS
"$MIPS_CXX" STD/EFEIndexedOperand.cpp -o ../compiled/STDEFEIndexedOperand.lib $FLAGS
"$MIPS_CXX" STD/EFEAddressOperand.cpp -o ../compiled/STDEFEAddressOperand.lib $FLAGS
"$MIPS_CXX" VS/EFEOperands.cpp -o ../compiled/VSEFEOperands.lib $FLAGS
"$MIPS_CXX" VS/EFEIndexedOperand.cpp -o ../compiled/VSEFEIndexedOperand.lib $FLAGS
"$MIPS_CXX" VS/EFEAddressOperand.cpp -o ../compiled/VSEFEAddressOperand.lib $FLAGS

# Shared control source is emitted into each overlay's disjoint owned regions.
"$MIPS_CXX" BTL/EFEDispatch.cpp -o ../compiled/BTLEFEDispatch.lib $FLAGS
"$MIPS_CXX" BTL/EFERun.cpp -o ../compiled/BTLEFERun.lib $FLAGS
"$MIPS_CXX" STD/EFEDispatch.cpp -o ../compiled/STDEFEDispatch.lib $FLAGS
"$MIPS_CXX" STD/EFERun.cpp -o ../compiled/STDEFERun.lib $FLAGS
"$MIPS_CXX" VS/EFEDispatch.cpp -o ../compiled/VSEFEDispatch.lib $FLAGS
"$MIPS_CXX" VS/EFERun.cpp -o ../compiled/VSEFERun.lib $FLAGS

# Shared EFE source; each overlay owns one emitted copy and its borrowed pointer.
for mode in BTL STD VS; do
    "$MIPS_CXX" EFE/Particles.cpp -o "../compiled/${mode}EFEParticles.lib" $FLAGS \
        -DEFE_initializeParticleEmitters=${mode}_initializeParticleEmitters \
        -DEFE_addParticleEmitter=${mode}_addParticleEmitter \
        -DEFE_tickParticleEmitters=${mode}_tickParticleEmitters \
        -DEFE_renderParticleEmitters=${mode}_renderParticleEmitters
done

# Battle uses the field camera and draws its fade over the tiles.
"$MIPS_CXX" BTL/EFEScreenFade.cpp -o ../compiled/BTLEFEScreenFade.lib $FLAGS
"$MIPS_CXX" BTL/EFEFixedCamera.cpp -o ../compiled/BTLEFECameraCommands.lib $FLAGS "-DEFE_ENTRY(name)=BTL_##name"
for mode in STD VS; do
    "$MIPS_CXX" EFE/ArenaScreenFade.cpp -o "../compiled/${mode}EFEScreenFade.lib" $FLAGS "-DEFE_ENTRY(name)=${mode}_##name"
    "$MIPS_CXX" EFE/ArenaFixedCamera.cpp -o "../compiled/${mode}EFECameraCommands.lib" $FLAGS "-DEFE_ENTRY(name)=${mode}_##name"
done

"$MIPS_CXX" BTL/ItemEffects.cpp -o ../compiled/BTLItemEffects.lib $FLAGS

# Shared combat sources, emitted only in their owning overlay.
for mode in BTL STD VS; do
    "$MIPS_CXX" StatusEffects.cpp -o "../compiled/${mode}StatusEffects.lib" $FLAGS "-DSTATUS_ENTRY(name)=${mode}_##name"
    "$MIPS_CXX" CombatRules.cpp -o "../compiled/${mode}CombatRules.lib" $FLAGS \
        "-DCOMBAT_ENTRY(name)=${mode}_##name" "-DCOMBAT_${mode}"
    "$MIPS_CXX" CombatMoves.cpp -o "../compiled/${mode}CombatMoves.lib" $FLAGS \
        "-DCOMBAT_ENTRY(name)=${mode}_##name" "-DCOMBAT_${mode}"
    "$MIPS_CXX" CombatMoveExecution.cpp -o "../compiled/${mode}CombatMoveExecution.lib" $FLAGS \
        "-DCOMBAT_ENTRY(name)=${mode}_##name" "-DCOMBAT_${mode}"
    "$MIPS_CXX" "${mode}/EFEControl.cpp" -o "../compiled/${mode}EFEControl.lib" $FLAGS "-DEFE_ENTRY(name)=${mode}_##name"
    "$MIPS_CXX" EFE/Arithmetic.cpp -o "../compiled/${mode}EFEArithmetic.lib" $FLAGS \
        -DEFE_applyVariableOperator=${mode}_applyEFEVariableOperator
    for unit in VectorArithmetic EntityQueries HitEntity TargetSelection AttackCollision TargetCollision SubEffect \
                BonePosition BoneQuery BoneTransform Compatibility Debug DiscardOperands EntityTransform FixedCamera Interpolation Line ModelColor ModelDraw Movement \
                Palette ParentTransfer ParticleCommands ParticleFlash ProjectedSprite Projection RadialWaves Random Ribbon RingTube Rotation \
                ScreenOverlay ScreenSprite ScrollingBackground TexturedQuad Trigonometry VectorGeometry ViewCommands WireframeBox; do
        "$MIPS_CXX" "EFE/${unit}.cpp" -o "../compiled/${mode}EFE${unit}.lib" $FLAGS "-DEFE_ENTRY(name)=${mode}_##name"
    done
    # Battle draws on field tiles at their saved origin. Only the arenas capture a palette for screen fades.
    if [[ $mode == BTL ]]; then
        origin_suffix="_COPY"
        arena=false
    else
        origin_suffix=""
        arena=true
    fi
    "$MIPS_CXX" EFE/WireframeGrid.cpp -o "../compiled/${mode}EFEWireframeGrid.lib" $FLAGS "-DEFE_ENTRY(name)=${mode}_##name" \
        "-DEFE_DRAWING_OFFSET_X=DRAWING_OFFSET_X${origin_suffix}" "-DEFE_DRAWING_OFFSET_Y=DRAWING_OFFSET_Y${origin_suffix}"
    bindings=(
        "-DEFE_ENTRY(name)=${mode}_##name"
        -DEFE_dispatchOpcode=${mode}_dispatchEFEOpcode
        -DEFE_tickEngine=${mode}_tickEFEEngine
        -DEFE_renderEngine=${mode}_renderEFEEngine
        -DEFE_initializeEngine=${mode}_initializeEFEEngine
        -DEFE_removeEngine=${mode}_removeEFEEngine
        -DEFE_isSetupScriptActive=${mode}_isEFESetupScriptActive
        -DEFE_finishLoading=${mode}_finishEFELoading
        -DEFE_initializeSubOpcodes=${mode}_initializeEFESubOpcodeTable
        -DEFE_initializeParticleEmitters=${mode}_initializeParticleEmitters
        -DEFE_tickParticleEmitters=${mode}_tickParticleEmitters
        -DEFE_renderParticleEmitters=${mode}_renderParticleEmitters
        -DEFE_initializeFlatBullets=${mode}_initializeFlatBullets
        -DEFE_removeAllFlatBullets=${mode}_removeAllFlatBullets
        -DEFE_tickUVAnimation=${mode}_tickEFEUVAnimation
        -DEFE_runScript=${mode}_runEFEScript
        -DEFE_clearSoundChannels=${mode}_clearEFESoundChannels
        -DEFE_stopSounds=${mode}_stopEFESounds
    )
    "$MIPS_CXX" CombatEffects.cpp -o "../compiled/${mode}CombatEffects.lib" $FLAGS "${bindings[@]}"
    "$MIPS_CXX" EFE/Loading.cpp EFE/Engine.cpp "-DEFE_ARENA=$arena" \
        -o "../compiled/${mode}EFELifecycle.lib" $FLAGS "${bindings[@]}"
    "$MIPS_CXX" EFE/Frame.cpp -o "../compiled/${mode}EFEFrame.lib" $FLAGS "${bindings[@]}"
    "$MIPS_CXX" EFE/Initialize.cpp -o "../compiled/${mode}EFEInitialize.lib" $FLAGS "${bindings[@]}"
    "$MIPS_CXX" EFE/Sound.cpp -o "../compiled/${mode}EFESound.lib" $FLAGS "${bindings[@]}"
    "$MIPS_CXX" EFE/UVAnimation.cpp -o "../compiled/${mode}EFEUVAnimation.lib" $FLAGS "-DEFE_ENTRY(name)=${mode}_##name"
    "$MIPS_CXX" EFE/SlotScript.cpp -o "../compiled/${mode}EFESlotScript.lib" $FLAGS "${bindings[@]}"
done

cd -
