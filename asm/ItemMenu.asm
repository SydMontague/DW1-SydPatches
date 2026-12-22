.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

;.org 0x800fc580
;  jal allocateItemMenuBox
;.org 0x800fc5b0
;  jal allocateItemMenuBox
;.org 0x800fcb98
;  jal allocateItemMenuBox
;.org 0x8010b6b4
;  jal allocateItemMenuBox
;.org 0x8010ba44
;  jal allocateItemMenuBox
;.org 0x8010bb78
;  jal allocateItemMenuBox
;.org 0x8010bc80
;  jal allocateItemMenuBox
;.org 0x8010bca8
;  jal allocateItemMenuBox
.org 0x8010bfdc
  jal allocateItemMenuBox
.org 0x8010c010
  jal allocateItemMenuBox
.org 0x8010c1a8
  jal allocateItemMenuBox
.org 0x8010c2fc
  jal allocateItemMenuBox
.org 0x8010c518
  jal allocateItemMenuBox
.org 0x8010c538
  jal allocateItemMenuBox

;.org 0x800fc650
;  jal destroyItemMenuBox
;.org 0x800fc658
;  jal destroyItemMenuBox
;.org 0x800fcbe4
;  jal destroyItemMenuBox
;.org 0x8010b720
;  jal destroyItemMenuBox
;.org 0x8010ba94
;  jal destroyItemMenuBox
;.org 0x8010bb98
;  jal destroyItemMenuBox
;.org 0x8010bcdc
;  jal destroyItemMenuBox
;.org 0x8010bce4
;  jal destroyItemMenuBox
.org 0x8010c044
  jal destroyItemMenuBox
.org 0x8010c04c
  jal destroyItemMenuBox
.org 0x8010c1e4
  jal destroyItemMenuBox
.org 0x8010c338
  jal destroyItemMenuBox
.org 0x8010c580
  jal destroyItemMenuBox
.org 0x8010c588
  jal destroyItemMenuBox

;.org 0x800fc668
;  jal createShopBitsBox
;.org 0x801040b8
;  jal createShopBitsBox
;.org 0x8010b730
;  jal createShopBitsBox
;.org 0x8010bcfc
;  jal createShopBitsBox
.org 0x8010c348
  jal createShopBitsBox


;.org 0x800fb50c
;  jal playShopSoundOnlyInSavannah
;.org 0x800fba48
;  jal playShopSoundOnlyInSavannah
;.org 0x8010bea0
;  jal playShopSoundOnlyInSavannah
;.org 0x8010bf50
;  jal playShopSoundOnlyInSavannah
.org 0x8010c6b4
  jal playShopSoundOnlyInSavannah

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

;.org 0x801087a0
;  jal itemKeeperFillItemList
;.org 0x80108864
;  jal itemKeeperFillItemList
;.org 0x80108974
;  jal itemKeeperFillItemList
;.org 0x80108a68
;  jal itemKeeperFillItemList
;.org 0x80108b70
;  jal itemKeeperFillItemList
;.org 0x80108c54
;  jal itemKeeperFillItemList
.org 0x8010c0a8
  jal itemKeeperFillItemList

.org 0x8010c0b0
  jal createItemKeeperWindow

.org 0x8010c1b0
  jal jukeboxFillTitleList

.org 0x8010c214
  jal createJukeboxMenu
  
.org 0x8010c304
  jal birdraFillTargetList

.org 0x8010c350
  jal createBirdraTransportMenu

.org 0x8010c540
  jal mojyaTradeFillItemList

.org 0x8010c5a0
  jal createMojyaTradeMenu

.org 0x8010c66c
  jal setMojyaItemTradedTrigger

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
