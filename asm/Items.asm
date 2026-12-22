.open "work/DIGIMON/TRN_REL.BIN",0x80088800
.psx

.org 0x8008a220
  jal getItemCount

.close


.open "work/DIGIMON/TRN2_REL.BIN",0x80088800
.psx

.org 0x8008ba24
  jal getItemCount

.close

.open "work/DIGIMON/FISH_REL.BIN",0x80070000
.psx

.org 0x80076338
  jal removeItem

.org 0x80079110
  jal giveItem
.org 0x800793c4
  jal giveItem

.close
