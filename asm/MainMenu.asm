.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

.org 0x80111bc0
  li.u a3, renderMainMenu
.org 0x80111bd4
  li.l a3, renderMainMenu

.org 0x801138c0
  jal renderMainMenu
.org 0x80113a30
  jal renderMainMenu


.org 0x80111bbc
  li.u a2, tickMainMenu
.org 0x80111bcc
  li.l a2, tickMainMenu

.org 0x801138b8
  jal tickMainMenu
.org 0x80113a28
  jal tickMainMenu

.org 0x80112a40
  nop
.org 0x80112ad4
  nop

.org 0x80111c94
  nop

.close
