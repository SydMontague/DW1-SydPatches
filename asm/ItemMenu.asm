.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

;.org 0x800fc580
;  jal allocateItemMenuBox
;.org 0x800fc5b0
;  jal allocateItemMenuBox
;.org 0x800fcb98
;  jal allocateItemMenuBox
.org 0x8010b6b4
  jal allocateItemMenuBox
.org 0x8010ba44
  jal allocateItemMenuBox
.org 0x8010bb78
  jal allocateItemMenuBox
.org 0x8010bc80
  jal allocateItemMenuBox
.org 0x8010bca8
  jal allocateItemMenuBox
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
.org 0x8010b720
  jal destroyItemMenuBox
.org 0x8010ba94
  jal destroyItemMenuBox
.org 0x8010bb98
  jal destroyItemMenuBox
.org 0x8010bcdc
  jal destroyItemMenuBox
.org 0x8010bce4
  jal destroyItemMenuBox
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

;.org 0x800fbc3c
;  jal showShopkeeperTextbox
;.org 0x800fc608
;  jal showShopkeeperTextbox
;.org 0x800fc630
;  jal showShopkeeperTextbox
;.org 0x800fc6c4
;  jal showShopkeeperTextbox
;.org 0x800fc708
;  jal showShopkeeperTextbox
;.org 0x800fc744
;  jal showShopkeeperTextbox
;.org 0x800fc758
;  jal showShopkeeperTextbox
;.org 0x800fc7b0
;  jal showShopkeeperTextbox
;.org 0x800fc7c8
;  jal showShopkeeperTextbox
;.org 0x800fc808
;  jal showShopkeeperTextbox
.org 0x8010b6d8
  jal showShopkeeperTextbox
.org 0x8010b700
  jal showShopkeeperTextbox
.org 0x8010b788
  jal showShopkeeperTextbox
.org 0x8010b7c4
  jal showShopkeeperTextbox
.org 0x8010b7d8
  jal showShopkeeperTextbox
.org 0x8010b820
  jal showShopkeeperTextbox
.org 0x8010b834
  jal showShopkeeperTextbox
.org 0x8010b890
  jal showShopkeeperTextbox
.org 0x8010b8c8
  jal showShopkeeperTextbox

;.org 0x800fc668
;  jal createShopBitsBox
;.org 0x801040b8
;  jal createShopBitsBox
.org 0x8010b730
  jal createShopBitsBox
.org 0x8010bcfc
  jal createShopBitsBox
.org 0x8010c348
  jal createShopBitsBox

;.org 0x800fab3c
;  jal getItemMenuFromType
;.org 0x800faef8
;  jal getItemMenuFromType
;.org 0x800fafb8
;  jal getItemMenuFromType
;.org 0x800fb9b8
;  jal getItemMenuFromType
;.org 0x800fca80
;  jal getItemMenuFromType
;.org 0x800fcfc8
;  jal getItemMenuFromType
;.org 0x800fd254
;  jal getItemMenuFromType
;.org 0x80107144
;  jal getItemMenuFromType
.org 0x80107e78
  jal getItemMenuFromType
.org 0x80108174
  jal getItemMenuFromType
.org 0x8010823c
  jal getItemMenuFromType

;.org 0x800fc6b4
;  jal createItemMenu
;.org 0x800fc6f8
;  jal createItemMenu
;.org 0x800fcc04
;  jal createItemMenu
.org 0x8010b778
  jal createItemMenu
.org 0x8010bd9c
  jal createItemMenu

;.org 0x800fc67c
;  jal showShopkeepSelection
.org 0x8010b744
  jal showShopkeepSelection

;.org 0x800fab48
;  jal isItemMenuBoxBusy
;.org 0x800fdcf4
;  jal isItemMenuBoxBusy
.org 0x80107e84
  jal isItemMenuBoxBusy
.org 0x80108344
  jal isItemMenuBoxBusy
.org 0x80108350
  jal isItemMenuBoxBusy
.org 0x801091ec
  jal isItemMenuBoxBusy
.org 0x80109500
  jal isItemMenuBoxBusy
.org 0x80109800
  jal isItemMenuBoxBusy

;.org 0x800fcb20
;  jal updateItemMenuStrings
;.org 0x800fd408
;  jal updateItemMenuStrings
;.org 0x800fd514
;  jal updateItemMenuStrings
;.org 0x801071e4
;  jal updateItemMenuStrings
;.org 0x80107aa0
;  jal updateItemMenuStrings
;.org 0x80107c30
;  jal updateItemMenuStrings
.org 0x80108664
  jal updateItemMenuStrings
.org 0x801086bc
  jal updateItemMenuStrings
.org 0x801092f8
  jal updateItemMenuStrings
.org 0x80109c0c
  jal updateItemMenuStrings

;.org 0x800fac18
;  jal createItemMenuAmountBox
.org 0x80107f98
  jal createItemMenuAmountBox

;.org 0x800fac38
;  jal createSingleCardConfirmBox
.org 0x80107f3c
  jal createSingleCardConfirmBox

;.org 0x800facf8
;  jal itemMenuCursorTop
.org 0x8010801c
  jal itemMenuCursorTop
.org 0x80109368
  jal itemMenuCursorTop
.org 0x8010966c
  jal itemMenuCursorTop

;.org 0x800fad08
;  jal itemMenuCursorUp
.org 0x8010802c
  jal itemMenuCursorUp
.org 0x80108540
  jal itemMenuCursorUp
.org 0x8010937c
  jal itemMenuCursorUp
.org 0x80109680
  jal itemMenuCursorUp
.org 0x8010997c
  jal itemMenuCursorUp

;.org 0x800fad44
;  jal itemMenuCursorBottom
.org 0x80108068
  jal itemMenuCursorBottom
.org 0x801093b8
  jal itemMenuCursorBottom
.org 0x801096bc
  jal itemMenuCursorBottom

;.org 0x800fad54
;  jal itemMenuCursorDown
.org 0x80108078
  jal itemMenuCursorDown
.org 0x80108590
  jal itemMenuCursorDown
.org 0x801093cc
  jal itemMenuCursorDown
.org 0x801096d0
  jal itemMenuCursorDown
.org 0x801099d0
  jal itemMenuCursorDown

;.org 0x800fadbc
;  jal createItemMenuDescriptionBox
.org 0x801085e0
  jal createItemMenuDescriptionBox

;.org 0x800fae34
;  jal renderItemMenuSprite
;.org 0x800fae70
;  jal renderItemMenuSprite
;.org 0x800faea0
;  jal renderItemMenuSprite
;.org 0x800faec8
;  jal renderItemMenuSprite
;.org 0x800faef0
;  jal renderItemMenuSprite
.org 0x801080e4
  jal renderItemMenuSprite
.org 0x80108114
  jal renderItemMenuSprite
.org 0x80108144
  jal renderItemMenuSprite
.org 0x8010816c
  jal renderItemMenuSprite
.org 0x80108fb8
  jal renderItemMenuSprite
.org 0x80108ff4
  jal renderItemMenuSprite
.org 0x80109438
  jal renderItemMenuSprite
.org 0x80109458
  jal renderItemMenuSprite
.org 0x8010973c
  jal renderItemMenuSprite
.org 0x8010975c
  jal renderItemMenuSprite

;.org 0x800faf04
;  jal renderItemMenuScrollBar
.org 0x80108180
  jal renderItemMenuScrollBar
.org 0x80108ffc
  jal renderItemMenuScrollBar
.org 0x80109464
  jal renderItemMenuScrollBar
.org 0x80109768
  jal renderItemMenuScrollBar

;.org 0x800faf8c
;  jal renderItemMenuItemList
.org 0x8010820c
  jal renderItemMenuItemList
.org 0x801091a4
  jal renderItemMenuItemList
.org 0x801094cc
  jal renderItemMenuItemList
.org 0x801097d0
  jal renderItemMenuItemList
.org 0x80109b98
  jal renderItemMenuItemList

;.org 0x800fb50c
;  jal playShopSoundOnlyInSavannah
;.org 0x800fba48
;  jal playShopSoundOnlyInSavannah
.org 0x8010bea0
  jal playShopSoundOnlyInSavannah
.org 0x8010bf50
  jal playShopSoundOnlyInSavannah
.org 0x8010c6b4
  jal playShopSoundOnlyInSavannah

;.org 0x800fb5ac
;  jal renderHorizontalLine
;.org 0x800fb5c0
;  jal renderHorizontalLine
.org 0x80109a24
  jal renderHorizontalLine

;.org 0x800fd504
;  jal itemMenuCursorMoveToBottom
.org 0x80108574
  jal itemMenuCursorMoveToBottom
.org 0x801099b4
  jal itemMenuCursorMoveToBottom

;.org 0x800fd3f8
;  jal itemMenuCursorMoveToTop
.org 0x80108524
  jal itemMenuCursorMoveToTop
.org 0x80109960
  jal itemMenuCursorMoveToTop

.org 0x80108f84
  jal renderKeeperTableBox
.org 0x80108fd4
  jal renderKeeperTableBox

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
.org 0x8010ab08
  jal terminateString

.org 0x8010b6bc
  jal fillRecycleShopItemList
.org 0x8010b844
  jal fillRecycleShopItemList

.org 0x8010bab4
  jal createCardMenu
.org 0x8010bbb8
  jal createCardMenu
.org 0x8010bd54
  jal createCardMenu

.org 0x8010ba4c
  jal hasAnyCardToBuy

.org 0x8010b93c
  jal showCardTextbox
.org 0x8010b970
  jal showCardTextbox
.org 0x8010b9a4
  jal showCardTextbox

.org 0x8010b928
  jal rollCard
.org 0x8010b95c
  jal rollCard
.org 0x8010b990
  jal rollCard

.org 0x8010bb80
  jal shopFillSellCardList
.org 0x8010bd4c
  jal shopFillSellCardList

.org 0x8010bd94
  jal shopFillMeritItemList

.org 0x801087a0
  jal itemKeeperFillItemList
.org 0x80108864
  jal itemKeeperFillItemList
.org 0x80108974
  jal itemKeeperFillItemList
.org 0x80108a68
  jal itemKeeperFillItemList
.org 0x80108b70
  jal itemKeeperFillItemList
.org 0x80108c54
  jal itemKeeperFillItemList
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
