.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

;;; Used for code in vanilla
.notice "Start Code Caves"

; unused libgs functions — repurposed as Cave6
.org 0x800957c0
.area 0x80096bcc-.
  .importobj "compiled/Cave6.lib"

  .notice "Cave6 Empty space left: " + (0x80096bcc-.) + " bytes"
  .fill 0x80096bcc-.
.endarea

.org 0x800a0a50
.area 0x800afd78-.
  .importobj "compiled/Cave1.lib"

  .notice "Cave1 Empty space left: " + (0x800afd78-.) + " bytes"
  .fill 0x800afd78-.
.endarea

.org 0x800b3d84
.area 0x800c67b4-.
  .importobj "compiled/Cave2.lib"

  .notice "Cave2 Empty space left: " + (0x800c67b4-.) + " bytes"
  .fill 0x800c67b4-.
.endarea

.org 0x800d3078
.area 0x800e9294-.
  .importobj "compiled/Cave3.lib"

  .notice "Cave3 Empty space left: " + (0x800e9294-.) + " bytes"
  .fill 0x800e9294-.
.endarea

.org 0x800e9ce8
.area 0x800e9ff4-.
  .importobj "compiled/Cave4.lib"

  .notice "Cave4 Empty space left: " + (0x800e9ff4-.) + " bytes"
  .fill 0x800e9ff4-.
.endarea

.org 0x800ec520
.area 0x8010fde4-.
  .importobj "compiled/CustomUI.lib"
  .importobj "compiled/Cave5.lib"

  .notice "Cave5 Empty space left: " + (0x8010fde4-.) + " bytes"
  .fill 0x8010fde4-.
.endarea

;;; Initialized memory, in vanilla only for data
.notice "Start Memory Caves"

.org 0x8011d190
.area 0x8012344c-.
;;;
; Relocated game data start. 
; Everything placed in here must only be referenced from code that can deal with it changing its address.
; This is to allow the data in here to be shuffled at will to suite whatever need.
;;;
RAISE_DATA:
  .include "asm/RaiseData.asm"
EVO_REQ_DATA:
  .include "asm/EvoReqs.asm"
EVO_GAINS_DATA:
  .include "asm/EvoGains.asm"
EVO_PATHS_DATA:
  .include "asm/EvoPaths.asm"

.align 4
  .importobj "compiled/utils.lib"
  .importobj "compiled/font.lib"
  
  .notice "Empty space left: " + (0x8012344c-.) + " bytes"
  .fill 0x8012344c-.
.endarea

; override some menu data
.org 0x80123860
.area 0x80124c0c-.
  .importobj "compiled/GameData.lib"

  .notice "Empty space left: " + (0x80124c0c-.) + " bytes"
  .fill 0x80124c0c-.
.endarea

; override item function table
.org 0x80127c5c
.area 0x80127eac-., 0

  .notice "Empty space left: " + (0x80127eac-.) + " bytes"
.endarea

; override map data
.org 0x801289f4
.area 0x801292d4
  .importobj "compiled/MapData.lib"

  .notice "Empty space left: " + (0x801292d4-.) + " bytes"
  .fill 0x801292d4-.
.endarea

; override vanilla evo reqs, statsgains, dynamic library data and other data implemented elsewhere
.org 0x8012a84c
.area 0x8012bbd0-.

  .notice "Empty space left: " + (0x8012bbd0-.) + " bytes"
  .fill 0x8012bbd0-.
.endarea

; override condition bubble data, some file paths
.org 0x8012cb8c
.area 0x8012ceb4-.

  .notice "Empty space left: " + (0x8012ceb4-.) + " bytes"
  .fill 0x8012ceb4-.
.endarea

.org 0x8012f36c
.area 0x8012ffc4-.
  .importobj "compiled/MusicNameList.lib"

  .notice "Empty space left: " + (0x8012ffc4-.) + " bytes"
  .fill 0x8012ffc4-.
.endarea

.org 0x80130438
.area 0x801307e0-., 0

  .notice "Empty space left: " + (0x801307e0-.) + " bytes"
.endarea

; main menu strings
.org 0x80130fe8
.area 0x801315f8-., 0

  .notice "Empty space left: " + (0x801315f8-.) + " bytes"
.endarea

; override some triangle menu data
.org 0x801340e4
.area 0x80134338-., 0

  .notice "Empty space left: " + (0x80134338-.) + " bytes"
.endarea

;;; Not caves, uninitialized memory
.notice "Start Uninitialized Caves"

; override vanilla attack objects, poop data
.org 0x80137a24
.area 0x80138460-.

  .notice "Empty space left: " + (0x80138460-.) + " bytes"
.endarea

; override vanilla rotation data
.org 0x80138694
.area 0x80138720-.

  .notice "Empty space left: " + (0x80138720-.) + " bytes"
.endarea

; override effect data
.org 0x801387b8
.area 0x80138c0c-.

  .notice "Empty space left: " + (0x80138c0c-.) + " bytes"
.endarea

; override chest object data
.org 0x80153408
.area 0x80153cc8-.

  .notice "Empty space left: " + (0x80153cc8-.) + " bytes"
.endarea

; override vanilla glyph rendering area
.org 0x801be958
.area 0x801bf768-.

  .notice "Empty space left: " + (0x801bf768-.) + " bytes"
.endarea

; fix CARD_DATA entry for Machinedramon not having set the correct digimonId
.org 0x801300dc
.byte 115

.close
