.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

.close


.open "work/DIGIMON/DGET_REL.BIN",0x80080800
.psx

.org 0x80081ad4
  jal allocateArray

.org 0x80081b34
  jal freeArray

.close
