.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

; crop name on registration (naive, needs better solution)
.org 0x801136a0
  li a2,0x0d
.org 0x80113980
  li a2,0x0d

; use non-bugged strncpy
.org 0x80112cf4
  j strncpy
  nop

;;; take savegame display names from save data instead of frame header
; increase stack size
.org 0x80112720
  addiu sp,sp,-0x550
.org 0x80112968
  addiu sp,sp,0x550
; data size read from memory card
.org 0x8011284c
  li v0,0x380
; data offset read from memory card
.org 0x80112864
  li a3,0x380
; new string offsets in read buffer
.org 0x80112800
  addiu s7,sp,0x50+0x67+0x280
  addiu s6,sp,0x50+0x38
; copy all 20 bytes of player name
.org 0x801128d0
  li a2,0x14
  .skip 4
  sb zero,0x17(v0)
; copy all 20 bytes of digimon type
.org 0x801128dc
  li a1,DIGIMON_DATA
  lbu v1,0x00(s6)
  li a0,0x34
  mult v1,a0
  addiu a0,s1,0x18
  mflo v1
  add a1,a1,v1
  jal strncpy
  li a2,0x14
; terminate area name
.org 0x8011290c
  sb zero,0x2c(v0)

;;; fix savegame related name stuff
.org 0x8011397c
  jal jis_strncpy
.org 0x8011369c
  jal jis_strncpy
.org 0x80111428
  addiu a0,a0,0x1930
  jal strcat
.org 0x8011143c
  addiu a0,a0,0x1930
  .skip 4
  jal strcat
.org 0x80111478
  addiu a0,a0,0x1930
  jal strcat
.org 0x80111fe4
  addiu a0,a0,0x1930
  jal strcat
.org 0x80111ff8
  addiu a0,a0,0x1930
  .skip 4
  jal strcat
.org 0x80112034
  addiu a0,a0,0x1930
  jal strcat
.org 0x801108a4
  addiu a0,a0,0x1930
  jal strcat
.org 0x801108b8
  addiu a0,a0,0x1930
  .skip 4
  jal strcat
.org 0x801108f4
  addiu a0,a0,0x1930
  jal strcat
;;;

.close
