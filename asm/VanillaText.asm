.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

;.org 0x800edcb0
;  jal renderString
;.org 0x800ede40
;  jal renderString
;.org 0x800ee548
;  jal renderString
;.org 0x800f27d8
;  jal renderString
;.org 0x800f73c4
;  jal renderString
;.org 0x800f73f8
;  jal renderString
;.org 0x800f7428
;  jal renderString
;.org 0x800f9e20
;  jal renderString
;.org 0x800fb13c
;  jal renderString
;.org 0x800fb6b0
;  jal renderString
;.org 0x800fbb88
;  jal renderString
;.org 0x800fbce4
;  jal renderString
;.org 0x800fbd1c
;  jal renderString
;.org 0x800fdf30
;  jal renderString
;.org 0x801001b4
;  jal renderString
;.org 0x80101388
;  jal renderString
;.org 0x8010911c
;  jal renderString
;.org 0x80109aec
;  jal renderString
;.org 0x80109b28
;  jal renderString
;.org 0x8010a50c
;  jal renderString
;.org 0x8010a59c
;  jal renderString
;.org 0x8010a62c
;  jal renderString
;.org 0x8010a704
;  jal renderString
;.org 0x8010b454
;  jal renderString
;.org 0x8010b4a8
;  jal renderString


;.org 0x80100d74
;  jal convertAsciiToJis
;.org 0x8010cf8c
;  jal convertAsciiToJis

.org 0x80110878
  jal asciiToShiftJIS
.org 0x801113fc
  jal asciiToShiftJIS
.org 0x80111fb8
  jal asciiToShiftJIS

;.org 0x80100d7c
;  jal swapShortBytes
;.org 0x8010cf98
;  jal swapShortBytes
;.org 0x8010cfe8
;  jal swapShortBytes

.org 0x8010eb0c
  jal clearTextArea

.org 0x8010fad0
  jal clearTextSubArea
.org 0x8010fc80
  jal clearTextSubArea

.org 0x8010fd88
  jal setTextColor
.org 0x8010fda0
  jal setTextColor

.org 0x8010eb4c
  jal drawString
.org 0x8010eb60
  jal drawString
.org 0x8010eb7c
  jal drawString
.org 0x8010eb90
  jal drawString
.org 0x8010ebac
  jal drawString
.org 0x8010ebc8
  jal drawString
.org 0x8010ebd8
  jal drawString
.org 0x8010ebf4
  jal drawString
.org 0x8010ec10
  jal drawString
.org 0x8010ec2c
  jal drawString
.org 0x8010ec3c
  jal drawString
.org 0x8010ec5c
  jal drawString
.org 0x8010ec78
  jal drawString
.org 0x8010ec88
  jal drawString
.org 0x8010ecb8
  jal drawString
.org 0x8010ecd4
  jal drawString
.org 0x8010ecf0
  jal drawString
.org 0x8010ed0c
  jal drawString
.org 0x8010ed28
  jal drawString
.org 0x8010ed44
  jal drawString
.org 0x8010ed60
  jal drawString
.org 0x8010ed7c
  jal drawString
.org 0x8010ed94
  jal drawString
.org 0x8010edc0
  jal drawString
.org 0x8010ee20
  jal drawString
.org 0x8010ee40
  jal drawString
.org 0x8010ee7c
  jal drawString
.org 0x8010eea4
  jal drawString
.org 0x8010eec0
  jal drawString
.org 0x8010eedc
  jal drawString
.org 0x8010eef4
  jal drawString
.org 0x8010ef20
  jal drawString
.org 0x8010ef78
  jal drawString
.org 0x8010ef98
  jal drawString
.org 0x8010efb4
  jal drawString
.org 0x8010efe8
  jal drawString
.org 0x8010f01c
  jal drawString
.org 0x8010f050
  jal drawString
.org 0x8010f084
  jal drawString
.org 0x8010f0b8
  jal drawString
.org 0x8010f0e4
  jal drawString
.org 0x8010f0fc
  jal drawString
.org 0x8010f138
  jal drawString
.org 0x8010f160
  jal drawString
.org 0x8010f180
  jal drawString
.org 0x8010f1ac
  jal drawString
.org 0x8010f1cc
  jal drawString
.org 0x8010f1f8
  jal drawString
.org 0x8010f214
  jal drawString
.org 0x8010f228
  jal drawString
.org 0x8010f244
  jal drawString
.org 0x8010f260
  jal drawString
.org 0x8010f28c
  jal drawString
.org 0x8010f2b4
  jal drawString
.org 0x8010f2d4
  jal drawString
.org 0x8010f300
  jal drawString
.org 0x8010f320
  jal drawString
.org 0x8010f34c
  jal drawString
.org 0x8010f364
  jal drawString
.org 0x8010f380
  jal drawString
.org 0x8010f39c
  jal drawString
.org 0x8010f3b8
  jal drawString
.org 0x8010f3d4
  jal drawString
.org 0x8010f3ec
  jal drawString
.org 0x8010f40c
  jal drawString
.org 0x8010f41c
  jal drawString
.org 0x8010f438
  jal drawString
.org 0x8010f450
  jal drawString
.org 0x8010f464
  jal drawString
.org 0x8010f47c
  jal drawString
.org 0x8010f4b0
  jal drawString
.org 0x8010f4c8
  jal drawString
.org 0x8010f4ec
  jal drawString
.org 0x8010f504
  jal drawString
.org 0x8010f528
  jal drawString
.org 0x8010f540
  jal drawString
.org 0x8010f564
  jal drawString
.org 0x8010f57c
  jal drawString
.org 0x8010f5a0
  jal drawString
.org 0x8010f5bc
  jal drawString
.org 0x8010f5f4
  jal drawString
.org 0x8010f62c
  jal drawString
.org 0x8010f664
  jal drawString
.org 0x8010f674
  jal drawString
.org 0x8010f684
  jal drawString
.org 0x8010f6a0
  jal drawString
.org 0x8010f6c4
  jal drawString
.org 0x8010f6e0
  jal drawString
.org 0x8010f708
  jal drawString
.org 0x8010f730
  jal drawString
.org 0x8010f784
  jal drawString
.org 0x8010f7c8
  jal drawString
.org 0x8010f7e0
  jal drawString
.org 0x8010f7f8
  jal drawString
.org 0x8010f814
  jal drawString
.org 0x8010f830
  jal drawString
.org 0x8010f844
  jal drawString
.org 0x8010f860
  jal drawString
.org 0x8010f87c
  jal drawString
.org 0x8010f898
  jal drawString
.org 0x8010f8ac
  jal drawString
.org 0x8010f8c8
  jal drawString
.org 0x8010f8e0
  jal drawString
.org 0x8010f950
  jal drawString
.org 0x8010f96c
  jal drawString
.org 0x8010f988
  jal drawString
.org 0x8010f9a4
  jal drawString
.org 0x8010f9c0
  jal drawString
.org 0x8010f9dc
  jal drawString
.org 0x8010f9f0
  jal drawString
.org 0x8010fa0c
  jal drawString
.org 0x8010fa28
  jal drawString
.org 0x8010fa44
  jal drawString
.org 0x8010fa5c
  jal drawString
.org 0x8010faf8
  jal drawString
.org 0x8010fb24
  jal drawString
.org 0x8010fb3c
  jal drawString
.org 0x8010fb54
  jal drawString
.org 0x8010fc30
  jal drawString
.org 0x8010fcdc
  jal drawString
.org 0x8010fd10
  jal drawString
.org 0x8010fd4c
  jal drawString
.org 0x8010fd78
  jal drawString
.org 0x8010fd98
  jal drawString

.close 


.open "work/DIGIMON/BTL_REL.BIN",0x80052ae0
.psx

.org 0x800635b4
  jal setEntityTextDigit
.org 0x80063c54
  jal setEntityTextDigit
.org 0x80063f74
  jal setEntityTextDigit
.org 0x800641d0
  jal setEntityTextDigit
.org 0x800643c0
  jal setEntityTextDigit

.org 0x80063f50
  jal convertValueToDigits

.org 0x8005d320
  jal drawEntityText

.org 0x80061f14
  jal renderString
.org 0x800630a8
  jal renderString

.org  0x80062ed4
  jal convertAsciiToJis
  
.org  0x80062edc
  jal swapShortBytes

.org 0x80062eec
  jal drawGlyph

.org 0x8006105c
jal clearTextSubArea
.org 0x80061e30
jal clearTextSubArea

.org 0x80062e5c
jal setTextColor

.org 0x800610c4
jal drawString
.org 0x8006110c
jal drawString
.org 0x80061eb0
jal drawString
.org 0x80061edc
jal drawString

.close


.open "work/DIGIMON/STD_REL.BIN",0x80052ae0
.psx

.org 0x80069bd8
  jal setEntityTextDigit
.org 0x8006a278
  jal setEntityTextDigit
.org 0x8006a598
  jal setEntityTextDigit
.org 0x8006a84c
  jal setEntityTextDigit
.org 0x8006aac4
  jal setEntityTextDigit

.org 0x80059424
  jal convertValueToDigits
.org 0x8005bedc
  jal convertValueToDigits
.org 0x8006a574
  jal convertValueToDigits

.org 0x80059260
  jal renderString
.org 0x8006338c
  jal renderString
.org 0x800633c0
  jal renderString
.org 0x800633f0
  jal renderString
.org 0x800684ec
  jal renderString


.org 0x800585a0
  jal clearTextArea
.org 0x80060ec8
  jal clearTextArea

.org 0x800683d0
  jal clearTextSubArea

.org 0x800585b0
  jal drawString
.org 0x800585c0
  jal drawString
.org 0x800585e0
  jal drawString
.org 0x80058614
  jal drawString
.org 0x80060ed8
  jal drawString
.org 0x80060eec
  jal drawString
.org 0x80060f30
  jal drawString
.org 0x80060ffc
  jal drawString
.org 0x80068470
  jal drawString
.org 0x8006849c
  jal drawString

.close

.open "work/DIGIMON/DGET_REL.BIN",0x80080800
.psx

.org 0x800812f0
  jal drawString

.org 0x80081324
  jal renderString
.org 0x80081744
  jal renderString
.org 0x8008177c
  jal renderString
.org 0x800817b8
  jal renderString
.org 0x800817f4
  jal renderString
.org 0x80081830
  jal renderString
.org 0x800818a0
  jal renderString
.org 0x80081a34
  jal renderString

.org 0x80080ac8
  jal intToStringSJIS

.close

.open "work/DIGIMON/VS_REL.BIN",0x80052ae0
.psx

.org 0x80060ed8
  jal setEntityTextDigit
.org 0x800615bc
  jal setEntityTextDigit
.org 0x800618f8
  jal setEntityTextDigit
.org 0x80061bac
  jal setEntityTextDigit
.org 0x80061e30
  jal setEntityTextDigit

.org 0x80057c48
  jal initStringFT4

.org 0x800579b0
  jal renderNumber
.org 0x800579dc
  jal renderNumber

.org 0x8005b15c
  jal convertValueToDigits
.org 0x800618d4
  jal convertValueToDigits

.org 0x8005f990
  jal renderString

.org 0x800583dc
  jal clearTextArea

.org 0x8005f87c
  jal clearTextSubArea

.org 0x800583ec
  jal drawString
.org 0x800583fc
  jal drawString
.org 0x80058410
  jal drawString
.org 0x8005f914
  jal drawString
.org 0x8005f940
  jal drawString

.close

.open "work/DIGIMON/TRN_REL.BIN",0x80088800
.psx

.org 0x8008da38
  jal setEntityTextDigit

.org 0x8008dae4
  jal renderNumber
.org 0x8008db4c
  jal renderNumber

.org 0x8008a72c
  jal renderString
.org 0x8008aa4c
  jal renderString
.org 0x8008aaa4
  jal renderString
.org 0x8008aad8
  jal renderString
.org 0x8008dc30
  jal renderString

.org 0x8008d5ac
  jal clearTextArea

.org 0x80089b40
  jal setTextColor
.org 0x80089b78
  jal setTextColor
.org 0x80089bb0
  jal setTextColor
.org 0x80089c00
  jal setTextColor
.org 0x80089c38
  jal setTextColor
.org 0x80089c64
  jal setTextColor

.org 0x80089b54
  jal drawString
.org 0x80089b8c
  jal drawString
.org 0x80089bc4
  jal drawString
.org 0x80089bd8
  jal drawString
.org 0x80089c14
  jal drawString
.org 0x80089c4c
  jal drawString
.org 0x80089c78
  jal drawString
.org 0x8008a968
  jal drawString
.org 0x8008a998
  jal drawString
.org 0x8008d648
  jal drawString
.org 0x8008d66c
  jal drawString
.org 0x8008d688
  jal drawString
.org 0x8008d69c
  jal drawString

.close


.open "work/DIGIMON/TRN2_REL.BIN",0x80088800
.psx

.org 0x8008c410
  jal setEntityTextDigit

.org 0x8008c4bc
  jal renderNumber
.org 0x8008c524
  jal renderNumber

.org 0x8008c608
  jal renderString

.org 0x8008bf84
  jal clearTextArea

.org 0x8008c020
  jal drawString
.org 0x8008c044
  jal drawString
.org 0x8008c060
  jal drawString
.org 0x8008c074
  jal drawString

.close


.open "work/DIGIMON/FISH_REL.BIN",0x80070000
.psx

.org 0x80070f6c
  jal renderItemAmount

.org 0x80070dc0
  jal renderString
.org 0x80071608
  jal renderString

.org 0x80071188
  jal clearTextArea
.org 0x800716e0
  jal clearTextArea

.org 0x80070b9c
  jal clearTextSubArea

.org 0x80070bb8
  jal drawString
.org 0x80071720
  jal drawString

.close
