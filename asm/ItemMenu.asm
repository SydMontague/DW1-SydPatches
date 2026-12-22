.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

;.org 0x800fe9c8
;  jal terminateString
;.org 0x800fec08
;  jal terminateString
;.org 0x800fed40
;  jal terminateString
;.org 0x800feecc
;  jal terminateString
;.org 0x800ff0d4
;  jal terminateString
;.org 0x8010ab08
;  jal terminateString

.close


.open "work/DIGIMON/DGET_REL.BIN",0x80080800
.psx

.org 0x80081684
  jal renderHorizontalLine

.org 0x80080b28
  jal terminateString
.org 0x80080d5c
  jal terminateString
.org 0x80080d6c
  jal terminateString

.close
