.open "work/DIGIMON/BTL_REL.BIN",0x80052ae0
.psx

; Shared EFE source is emitted only in this owning overlay.
.org 0x80064a80
.area 0x80064e0c-.
  .importobj "compiled/BTLEFEFrame.lib"
  .notice "BTL EFE tick/render space left: " + (0x80064e0c-.) + " bytes"
  .fill 0x80064e0c-.
.endarea

; Keep the vanilla sound clear function before the replacement stop operation.
.org 0x80064e48
.area 0x80066198-.
  .importobj "compiled/BTLEFESound.lib"
  .importobj "compiled/BTLEFELifecycle.lib"
  .importobj "compiled/BTLEFEParticles.lib"
  .importobj "compiled/BTLEFEUVAnimation.lib"
  .notice "BTL EFE sound, lifecycle, particles and UV animation space left: " + (0x80066198-.) + " bytes"
  .fill 0x80066198-.
.endarea

.org 0x800661d8
.area 0x80066260-.
  .importobj "compiled/BTLEFESlotScript.lib"
  .notice "BTL EFE slot script space left: " + (0x80066260-.) + " bytes"
  .fill 0x80066260-.
.endarea

.org 0x800663c8
.area 0x80066414-.
  .notice "BTL EFE retired isTargetUnhit space left: " + (0x80066414-.) + " bytes"
  .fill 0x80066414-.
.endarea

.org 0x8006645c
.area 0x800665a4-.
  .importobj "compiled/BTLEFEScreenFade.lib"
  .notice "BTL EFE screen fade space left: " + (0x800665a4-.) + " bytes"
  .fill 0x800665a4-.
.endarea

.org 0x800665a4
.area 0x80066f84-.
  .importobj "compiled/BTLEFEAttackCollision.lib"
  .importobj "compiled/BTLEFEScreenOverlay.lib"
  .notice "BTL EFE attack collision and screen overlay space left: " + (0x80066f84-.) + " bytes"
  .fill 0x80066f84-.
.endarea

.org 0x80066f84
.area 0x800684a8-.
  .importobj "compiled/BTLEFERingTube.lib"
  .importobj "compiled/BTLEFERibbon.lib"
  .importobj "compiled/BTLEFERadialWaves.lib"
  .notice "BTL EFE ring tube, ribbon and radial waves space left: " + (0x800684a8-.) + " bytes"
  .fill 0x800684a8-.
.endarea

.org 0x800684c8
.area 0x80068e98-.
  .importobj "compiled/BTLEFEPalette.lib"
  .importobj "compiled/BTLEFEModelDraw.lib"
  .importobj "compiled/BTLEFEEntityQueries.lib"
  .importobj "compiled/BTLEFEBonePosition.lib"
  .notice "BTL EFE palettes, model drawing, entity queries and bone positioning space left: " + (0x80068e98-.) + " bytes"
  .fill 0x80068e98-.
.endarea

.org 0x80069184
.area 0x8006969c-.
  .importobj "compiled/BTLEFEWireframeGrid.lib"
  .notice "BTL EFE wireframe grid space left: " + (0x8006969c-.) + " bytes"
  .fill 0x8006969c-.
.endarea

.org 0x800696b0
.area 0x80069978-.
  .importobj "compiled/BTLEFEWireframeBox.lib"
  .notice "BTL EFE wireframe box space left: " + (0x80069978-.) + " bytes"
  .fill 0x80069978-.
.endarea

.org 0x80069d34
.area 0x80069e10-.
  .importobj "compiled/BTLEFECameraCommands.lib"
  .importobj "compiled/BTLEFEFixedCamera.lib"
  .notice "BTL EFE fixed camera space left: " + (0x80069e10-.) + " bytes"
  .fill 0x80069e10-.
.endarea

.org 0x80069e10
.area 0x80069fcc-.
  .importobj "compiled/BTLEFEInterpolation.lib"
  .notice "BTL EFE Interpolation space left: " + (0x80069fcc-.) + " bytes"
  .fill 0x80069fcc-.
.endarea

.org 0x80069fcc
.area 0x8006a20c-.
  .importobj "compiled/BTLEFELine.lib"
  .notice "BTL EFE line space left: " + (0x8006a20c-.) + " bytes"
  .fill 0x8006a20c-.
.endarea

.org 0x8006a20c
.area 0x8006ac58-.
  .importobj "compiled/BTLEFEMovement.lib"
  .importobj "compiled/BTLEFEVectorArithmetic.lib"
  .importobj "compiled/BTLEFEHitEntity.lib"
  .notice "BTL EFE movement, vector arithmetic and hit queries space left: " + (0x8006ac58-.) + " bytes"
  .fill 0x8006ac58-.
.endarea

.org 0x8006acd4
.area 0x8006b6dc-.
  .importobj "compiled/BTLEFEBoneTransform.lib"
  .importobj "compiled/BTLEFERotation.lib"
  .importobj "compiled/BTLEFETargetCollision.lib"
  .importobj "compiled/BTLEFEBoneQuery.lib"
  .notice "BTL EFE bone transforms, rotation and target collision space left: " + (0x8006b6dc-.) + " bytes"
  .fill 0x8006b6dc-.
.endarea

.org 0x8006bd98
.area 0x8006bec0-.
  .notice "BTL EFE retired setTransformToBoneOffset space left: " + (0x8006bec0-.) + " bytes"
  .fill 0x8006bec0-.
.endarea

.org 0x8006bfac
.area 0x8006c9a0-.
  .importobj "compiled/BTLEFETrigonometry.lib"
  .importobj "compiled/BTLEFEProjectedSprite.lib"
  .importobj "compiled/BTLEFEParticleFlash.lib"
  .importobj "compiled/BTLEFEScreenSprite.lib"
  .notice "BTL EFE trigonometry and sprites space left: " + (0x8006c9a0-.) + " bytes"
  .fill 0x8006c9a0-.
.endarea

.org 0x8006c9f8
.area 0x8006d08c-.
  .importobj "compiled/BTLEFETargetSelection.lib"
  .importobj "compiled/BTLEFEModelColor.lib"
  .importobj "compiled/BTLEFEEntityTransform.lib"
  .importobj "compiled/BTLEFEProjection.lib"
  .notice "BTL EFE target selection, model color, entity transforms and projection space left: " + (0x8006d08c-.) + " bytes"
  .fill 0x8006d08c-.
.endarea

.org 0x8006d0b0
.area 0x8006d8fc-.
  .importobj "compiled/BTLEFEParentTransfer.lib"
  .importobj "compiled/BTLEFEVectorGeometry.lib"
  .notice "BTL EFE parent transfers and vector geometry space left: " + (0x8006d8fc-.) + " bytes"
  .fill 0x8006d8fc-.
.endarea

.org 0x8006d994
.area 0x8006e74c-.
  .importobj "compiled/BTLEFESubEffect.lib"
  .importobj "compiled/BTLEFEAddressOperand.lib"
  .importobj "compiled/BTLEFEDispatch.lib"
  .importobj "compiled/BTLEFEIndexedOperand.lib"
  .importobj "compiled/BTLEFEControl.lib"
  .importobj "compiled/BTLEFEOperands.lib"
  .importobj "compiled/BTLEFEArithmetic.lib"
  .importobj "compiled/BTLEFEInitialize.lib"
  .notice "BTL EFE subeffects, interpreter and initialization space left: " + (0x8006e74c-.) + " bytes"
  .fill 0x8006e74c-.
.endarea

.org 0x8006e868
.area 0x8006eb20-.
  .notice "BTL retired parallel lines space left: " + (0x8006eb20-.) + " bytes"
  .fill 0x8006eb20-.
.endarea

.org 0x8006eba8
.area 0x8006ed24-.
  .importobj "compiled/BTLEFERun.lib"
  .notice "BTL EFERun space left: " + (0x8006ed24-.) + " bytes"
  .fill 0x8006ed24-.
.endarea

.org 0x8006ffb4
.area 0x80070064-.
  .notice "BTL retired aura model coloring space left: " + (0x80070064-.) + " bytes"
  .fill 0x80070064-.
.endarea

.org 0x8007364c
.area 0x800736ec-.
  .notice "BTL retired EFE operator table space left: " + (0x800736ec-.) + " bytes"
  .fill 0x800736ec-.
.endarea

.org 0x80073704
.area 0x8007372c-.
  .notice "BTL retired wireframe edges and radial wave UVs space left: " + (0x8007372c-.) + " bytes"
  .fill 0x8007372c-.
.endarea

; EFE radial wave, ribbon, ring tube and screen overlay subopcodes
.org 0x80073590
  .word BTL_renderRadialWaves
.org 0x80073598
  .word BTL_initializeRibbonPoints
.org 0x800735a0
  .word BTL_tickRibbonPoints
.org 0x800735a8
  .word BTL_renderRibbonStrip
.org 0x800735b0
  .word BTL_renderRingTube
.org 0x800735b8
  .word BTL_renderScreenOverlay

; EFE line subopcode
.org 0x800734e0
  .word BTL_renderEFELine

; EFE wireframe subopcodes
.org 0x80073510
  .word BTL_renderWireframeGrid
.org 0x80073520
  .word BTL_renderWireframeBox

; EFE fixed camera subopcodes
.org 0x800734f8
  .word BTL_setupFixedCamera
.org 0x80073500
  .word BTL_restoreCameraView

; EFE screen fade subopcode
.org 0x800735e0
  .word BTL_renderScreenFade

; EFE sprite drawing subopcodes
.org 0x80073330
  .word BTL_renderCenteredSprite
.org 0x800733a0
  .word BTL_renderScreenSprite
.org 0x800733b0
  .word BTL_renderParticleFlashSprite
.org 0x800733c0
  .word BTL_renderProjectedSprite

; EFE model color subopcode
.org 0x80073378
  .word BTL_setEFEModelObjectColor

; BTL_initializeFinisherAuraModel
.org 0x800709c4
  jal BTL_setTMDObjectColor
.org 0x800709d4
  jal BTL_setTMDObjectColor
.org 0x800709e4
  jal BTL_setTMDObjectColor
.org 0x800709f4
  jal BTL_setTMDObjectColor
.org 0x80070a04
  jal BTL_setTMDObjectColor

; EFE UV animation subopcodes
.org 0x80073308
  .word BTL_initializeUVAnim
.org 0x80073418
  .word BTL_getUVAnimTimer

; BTL_addParticleEmitter
.org 0x80073380
  .word BTL_addParticleEmitter

; BTL_applyEFEVariableOperator
.org 0x80073614
  .word BTL_applyEFEVariableOperator

; EFE palette upload subopcodes
.org 0x80073570
  .word BTL_loadClutColors
.org 0x80073580
  .word BTL_addClutLoadPrim

; EFE model drawing subopcodes
.org 0x80073318
  .word BTL_drawTMD
.org 0x80073568
  .word BTL_drawTMDYXZ
.org 0x80073578
  .word BTL_drawTMDScreenSpace

; EFE subeffects and attack collision
.org 0x80073310
  .word BTL_initializeSubEffectInstructions
.org 0x80073340
  .word BTL_addAttackObjectToTarget
.org 0x80073348
  .word BTL_applyDefaultBoxAttackHit
.org 0x80073410
  .word BTL_checkTargetCollision
.org 0x800735c8
  .word BTL_applyLineAttackHit
.org 0x800735d0
  .word BTL_applyRadiusAttackHit
.org 0x800735d8
  .word BTL_applyBoxAttackHit
.org 0x80073648
  .word BTL_spawnSubEffect

; EFE source/target selection and entity queries
.org 0x80073388
  .word BTL_selectNextTargetEntity
.org 0x800733b8
  .word BTL_getTargetDigimonSize
.org 0x80073428
  .word BTL_getSourceDigimonSize
.org 0x80073460
  .word BTL_findHitEntity
.org 0x80073470
  .word BTL_setTargetToHitEntity
.org 0x80073558
  .word BTL_selectRandomTargetEntity
.org 0x80073600
  .word BTL_isTargetUnhit

; EFE vector arithmetic subopcodes
.org 0x80073488
  .word BTL_addVectors
.org 0x80073490
  .word BTL_subtractVectors
.org 0x80073498
  .word BTL_multiplyVectors
.org 0x800734a0
  .word BTL_divideVectors
.org 0x800734b0
  .word BTL_shiftVectorsRight
.org 0x80073538
  .word BTL_multiplyVectorByScalar
.org 0x80073540
  .word BTL_divideVectorByScalar
.org 0x80073548
  .word BTL_maskVectorByScalar

; BTL_loadNextEFEFile
.org 0x800661d0
  j BTL_loadNextEFEFile

; BTL_removeEFEEngine
.org 0x80059050
  jal BTL_removeEFEEngine

; BTL_runEFESlotScript
.org 0x800662c0
  jal BTL_runEFESlotScript

; Engine removal now owns slot unloading; the existing delay slot is nop.
.org 0x80059048
  nop

; BTL_applyHomingMovement
.org 0x80073420
  .word BTL_applyHomingMovement

; BTL_calculateCosine
.org 0x80073438
  .word BTL_calculateCosine

; BTL_calculatePolarOffset
.org 0x800733c8
  .word BTL_calculatePolarOffset

; BTL_calculateSine
.org 0x80073430
  .word BTL_calculateSine

; BTL_centerTransformOnEntities
.org 0x800734b8
  .word BTL_centerTransformOnEntities

; BTL_combineRotations
.org 0x800734d8
  .word BTL_combineRotations

; BTL_convertToViewSpace
.org 0x80073550
  .word BTL_convertToViewSpace

; BTL_copyFromParentTransform
.org 0x800733d0
  .word BTL_copyFromParentTransform

; BTL_copyTargetEntityPosition
.org 0x80073370
  .word BTL_copyTargetEntityPosition

; BTL_copyToParentTransform
.org 0x800734e8
  .word BTL_copyToParentTransform

; BTL_copyVector
.org 0x80073480
  .word BTL_copyVector

; BTL_faceTargetEntity
.org 0x800735c0
  .word BTL_faceTargetEntity

; BTL_getCameraRotation
.org 0x80073560
  .word BTL_getCameraRotation

; BTL_getScatteredSpawnPosition
.org 0x80073350
  .word BTL_getScatteredSpawnPosition

; BTL_getSourceBoneTransform
.org 0x800734f0
  .word BTL_getSourceBoneTransform

; BTL_getTargetBoneTransform
.org 0x800734c0
  .word BTL_getTargetBoneTransform

; BTL_getVectorEulerAngles
.org 0x80073458
  .word BTL_getVectorEulerAngles

; BTL_getVectorLength
.org 0x80073478
  .word BTL_getVectorLength

; BTL_initializeEFETransform
.org 0x80073320
  .word BTL_initializeEFETransform

; BTL_interpolateValue
.org 0x80073440
  .word BTL_interpolateValue

; BTL_interpolateVector
.org 0x80073360
  .word BTL_interpolateVector

; BTL_maskVectors
.org 0x800734a8
  .word BTL_maskVectors

; BTL_normalizeRotationAngles
.org 0x80073468
  .word BTL_normalizeRotationAngles
.org 0x800734d0
  .word BTL_normalizeRotationAngles

; BTL_projectPositionToScreen
.org 0x800733a8
  .word BTL_projectPositionToScreen

; BTL_rotateShortVector
.org 0x80073328
  .word BTL_rotateShortVector

; BTL_rotateTransformTowardPoint
.org 0x80073408
  .word BTL_rotateTransformTowardPoint

; BTL_rotateVectorByAngles
.org 0x800734c8
  .word BTL_rotateVectorByAngles

; BTL_setTransformToBoneMatrix
.org 0x80073528
  .word BTL_setTransformToBoneMatrix

; BTL_setTransformToBoneOffset
.org 0x800733e8
  .word BTL_setTransformToBoneOffset

; BTL_setTransformToSourceBone
.org 0x80073400
  .word BTL_setTransformToSourceBone

; BTL_setTransformToTargetBone
.org 0x80073338
  .word BTL_setTransformToTargetBone

; BTL_steerTransformTowardPoint
.org 0x80073368
  .word BTL_steerTransformTowardPoint

.close
