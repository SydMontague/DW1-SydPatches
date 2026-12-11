.open "work/DIGIMON/STD_REL.BIN",0x80052ae0
.psx

; Shared EFE source is emitted only in this owning overlay.
.org 0x8006d168
.area 0x8006d4f4-.
  .importobj "compiled/STDEFEFrame.lib"
  .notice "STD EFE tick/render space left: " + (0x8006d4f4-.) + " bytes"
  .fill 0x8006d4f4-.
.endarea

; Keep the vanilla sound clear function before the replacement stop operation.
.org 0x8006d530
.area 0x8006e880-.
  .importobj "compiled/STDEFESound.lib"
  .importobj "compiled/STDEFELifecycle.lib"
  .importobj "compiled/STDEFEParticles.lib"
  .importobj "compiled/STDEFEUVAnimation.lib"
  .notice "STD EFE sound, lifecycle, particles and UV animation space left: " + (0x8006e880-.) + " bytes"
  .fill 0x8006e880-.
.endarea

.org 0x8006e8fc
.area 0x8006e984-.
  .importobj "compiled/STDEFESlotScript.lib"
  .notice "STD EFE slot script space left: " + (0x8006e984-.) + " bytes"
  .fill 0x8006e984-.
.endarea

.org 0x8006eaec
.area 0x8006eb38-.
  .notice "STD EFE retired isTargetUnhit space left: " + (0x8006eb38-.) + " bytes"
  .fill 0x8006eb38-.
.endarea

.org 0x8006eb80
.area 0x8006eb9c-.
  .importobj "compiled/STDEFEScreenFade.lib"
  .notice "STD EFE screen fade space left: " + (0x8006eb9c-.) + " bytes"
  .fill 0x8006eb9c-.
.endarea

.org 0x8006eb9c
.area 0x8006f57c-.
  .importobj "compiled/STDEFEAttackCollision.lib"
  .importobj "compiled/STDEFEScreenOverlay.lib"
  .notice "STD EFE attack collision and screen overlay space left: " + (0x8006f57c-.) + " bytes"
  .fill 0x8006f57c-.
.endarea

.org 0x8006f57c
.area 0x80070a40-.
  .importobj "compiled/STDEFERingTube.lib"
  .importobj "compiled/STDEFERibbon.lib"
  .importobj "compiled/STDEFERadialWaves.lib"
  .notice "STD EFE ring tube, ribbon and radial waves space left: " + (0x80070a40-.) + " bytes"
  .fill 0x80070a40-.
.endarea

.org 0x80070a60
.area 0x80071430-.
  .importobj "compiled/STDEFEPalette.lib"
  .importobj "compiled/STDEFEModelDraw.lib"
  .importobj "compiled/STDEFEEntityQueries.lib"
  .importobj "compiled/STDEFEBonePosition.lib"
  .notice "STD EFE palettes, model drawing, entity queries and bone positioning space left: " + (0x80071430-.) + " bytes"
  .fill 0x80071430-.
.endarea

.org 0x8007171c
.area 0x80071c58-.
  .importobj "compiled/STDEFEWireframeGrid.lib"
  .notice "STD EFE wireframe grid space left: " + (0x80071c58-.) + " bytes"
  .fill 0x80071c58-.
.endarea

.org 0x80071c6c
.area 0x80071f34-.
  .importobj "compiled/STDEFEWireframeBox.lib"
  .notice "STD EFE wireframe box space left: " + (0x80071f34-.) + " bytes"
  .fill 0x80071f34-.
.endarea

.org 0x800722f0
.area 0x8007241c-.
  .importobj "compiled/STDEFECameraCommands.lib"
  .notice "STD EFE fixed camera space left: " + (0x8007241c-.) + " bytes"
  .fill 0x8007241c-.
.endarea

.org 0x8007241c
.area 0x800725d8-.
  .importobj "compiled/STDEFEInterpolation.lib"
  .importobj "compiled/STDEFEFixedCamera.lib"
  .notice "STD EFE interpolation and fixed view space left: " + (0x800725d8-.) + " bytes"
  .fill 0x800725d8-.
.endarea

.org 0x800725d8
.area 0x80072818-.
  .importobj "compiled/STDEFELine.lib"
  .notice "STD EFE line space left: " + (0x80072818-.) + " bytes"
  .fill 0x80072818-.
.endarea

.org 0x80072818
.area 0x80073264-.
  .importobj "compiled/STDEFEMovement.lib"
  .importobj "compiled/STDEFEVectorArithmetic.lib"
  .importobj "compiled/STDEFEHitEntity.lib"
  .notice "STD EFE movement, vector arithmetic and hit queries space left: " + (0x80073264-.) + " bytes"
  .fill 0x80073264-.
.endarea

.org 0x800732e0
.area 0x80073ce8-.
  .importobj "compiled/STDEFEBoneTransform.lib"
  .importobj "compiled/STDEFERotation.lib"
  .importobj "compiled/STDEFETargetCollision.lib"
  .importobj "compiled/STDEFEBoneQuery.lib"
  .notice "STD EFE bone transforms, rotation and target collision space left: " + (0x80073ce8-.) + " bytes"
  .fill 0x80073ce8-.
.endarea

.org 0x800743a4
.area 0x800744cc-.
  .notice "STD EFE retired setTransformToBoneOffset space left: " + (0x800744cc-.) + " bytes"
  .fill 0x800744cc-.
.endarea

.org 0x800745b8
.area 0x80074f7c-.
  .importobj "compiled/STDEFETrigonometry.lib"
  .importobj "compiled/STDEFEProjectedSprite.lib"
  .importobj "compiled/STDEFEParticleFlash.lib"
  .importobj "compiled/STDEFEScreenSprite.lib"
  .notice "STD EFE trigonometry and sprites space left: " + (0x80074f7c-.) + " bytes"
  .fill 0x80074f7c-.
.endarea

.org 0x80074fd4
.area 0x80075668-.
  .importobj "compiled/STDEFETargetSelection.lib"
  .importobj "compiled/STDEFEModelColor.lib"
  .importobj "compiled/STDEFEEntityTransform.lib"
  .importobj "compiled/STDEFEProjection.lib"
  .notice "STD EFE target selection, model color, entity transforms and projection space left: " + (0x80075668-.) + " bytes"
  .fill 0x80075668-.
.endarea

.org 0x8007568c
.area 0x80075ed8-.
  .importobj "compiled/STDEFEParentTransfer.lib"
  .importobj "compiled/STDEFEVectorGeometry.lib"
  .notice "STD EFE parent transfers and vector geometry space left: " + (0x80075ed8-.) + " bytes"
  .fill 0x80075ed8-.
.endarea

.org 0x80075f70
.area 0x80076d28-.
  .importobj "compiled/STDEFESubEffect.lib"
  .importobj "compiled/STDEFEAddressOperand.lib"
  .importobj "compiled/STDEFEDispatch.lib"
  .importobj "compiled/STDEFEIndexedOperand.lib"
  .importobj "compiled/STDEFEControl.lib"
  .importobj "compiled/STDEFEOperands.lib"
  .importobj "compiled/STDEFEArithmetic.lib"
  .importobj "compiled/STDEFEInitialize.lib"
  .notice "STD EFE subeffects, interpreter and initialization space left: " + (0x80076d28-.) + " bytes"
  .fill 0x80076d28-.
.endarea

.org 0x80076e44
.area 0x800770c0-.
  .notice "STD retired parallel lines space left: " + (0x800770c0-.) + " bytes"
  .fill 0x800770c0-.
.endarea

.org 0x80077148
.area 0x800772c4-.
  .importobj "compiled/STDEFERun.lib"
  .notice "STD EFERun space left: " + (0x800772c4-.) + " bytes"
  .fill 0x800772c4-.
.endarea

.org 0x80078554
.area 0x80078604-.
  .notice "STD retired aura model coloring space left: " + (0x80078604-.) + " bytes"
  .fill 0x80078604-.
.endarea

.org 0x8007ae68
.area 0x8007af08-.
  .notice "STD retired EFE operator table space left: " + (0x8007af08-.) + " bytes"
  .fill 0x8007af08-.
.endarea

.org 0x8007af20
.area 0x8007af48-.
  .notice "STD retired wireframe edges and radial wave UVs space left: " + (0x8007af48-.) + " bytes"
  .fill 0x8007af48-.
.endarea

; EFE radial wave, ribbon, ring tube and screen overlay subopcodes
.org 0x8007adac
  .word STD_renderRadialWaves
.org 0x8007adb4
  .word STD_initializeRibbonPoints
.org 0x8007adbc
  .word STD_tickRibbonPoints
.org 0x8007adc4
  .word STD_renderRibbonStrip
.org 0x8007adcc
  .word STD_renderRingTube
.org 0x8007add4
  .word STD_renderScreenOverlay

; EFE line subopcode
.org 0x8007acfc
  .word STD_renderEFELine

; EFE wireframe subopcodes
.org 0x8007ad2c
  .word STD_renderWireframeGrid
.org 0x8007ad3c
  .word STD_renderWireframeBox

; EFE fixed camera subopcodes
.org 0x8007ad14
  .word STD_setupFixedCamera
.org 0x8007ad1c
  .word STD_restoreCameraView

; EFE screen fade subopcode
.org 0x8007adfc
  .word STD_renderScreenFade

; EFE sprite drawing subopcodes
.org 0x8007ab4c
  .word STD_renderCenteredSprite
.org 0x8007abbc
  .word STD_renderScreenSprite
.org 0x8007abcc
  .word STD_renderParticleFlashSprite
.org 0x8007abdc
  .word STD_renderProjectedSprite

; EFE model color subopcode
.org 0x8007ab94
  .word STD_setEFEModelObjectColor

; STD_initializeFinisherAuraModel
.org 0x80078f64
  jal STD_setTMDObjectColor
.org 0x80078f74
  jal STD_setTMDObjectColor
.org 0x80078f84
  jal STD_setTMDObjectColor
.org 0x80078f94
  jal STD_setTMDObjectColor
.org 0x80078fa4
  jal STD_setTMDObjectColor

; EFE UV animation subopcodes
.org 0x8007ab24
  .word STD_initializeUVAnim
.org 0x8007ac34
  .word STD_getUVAnimTimer

; STD_addParticleEmitter
.org 0x8007ab9c
  .word STD_addParticleEmitter

; STD_initializeEFEEngine
.org 0x8005f074
  jal STD_initializeEFEEngine

; STD_applyEFEVariableOperator
.org 0x8007ae30
  .word STD_applyEFEVariableOperator

; EFE palette upload subopcodes
.org 0x8007ad8c
  .word STD_loadClutColors
.org 0x8007ad9c
  .word STD_addClutLoadPrim

; EFE model drawing subopcodes
.org 0x8007ab34
  .word STD_drawTMD
.org 0x8007ad84
  .word STD_drawTMDYXZ
.org 0x8007ad94
  .word STD_drawTMDScreenSpace

; EFE subeffects and attack collision
.org 0x8007ab2c
  .word STD_initializeSubEffectInstructions
.org 0x8007ab5c
  .word STD_addAttackObjectToTarget
.org 0x8007ab64
  .word STD_applyDefaultBoxAttackHit
.org 0x8007ac2c
  .word STD_checkTargetCollision
.org 0x8007ade4
  .word STD_applyLineAttackHit
.org 0x8007adec
  .word STD_applyRadiusAttackHit
.org 0x8007adf4
  .word STD_applyBoxAttackHit
.org 0x8007ae64
  .word STD_spawnSubEffect

; EFE source/target selection and entity queries
.org 0x8007aba4
  .word STD_selectNextTargetEntity
.org 0x8007abd4
  .word STD_getTargetDigimonSize
.org 0x8007ac44
  .word STD_getSourceDigimonSize
.org 0x8007ac7c
  .word STD_findHitEntity
.org 0x8007ac8c
  .word STD_setTargetToHitEntity
.org 0x8007ad74
  .word STD_selectRandomTargetEntity
.org 0x8007ae1c
  .word STD_isTargetUnhit

; EFE vector arithmetic subopcodes
.org 0x8007aca4
  .word STD_addVectors
.org 0x8007acac
  .word STD_subtractVectors
.org 0x8007acb4
  .word STD_multiplyVectors
.org 0x8007acbc
  .word STD_divideVectors
.org 0x8007accc
  .word STD_shiftVectorsRight
.org 0x8007ad54
  .word STD_multiplyVectorByScalar
.org 0x8007ad5c
  .word STD_divideVectorByScalar
.org 0x8007ad64
  .word STD_maskVectorByScalar

; STD_loadNextEFEFile
.org 0x8006e8dc
  jal STD_loadNextEFEFile

; STD_removeEFEEngine
.org 0x80060a84
  jal STD_removeEFEEngine

; STD_runEFESlotScript
.org 0x8006e9e4
  jal STD_runEFESlotScript

; Engine removal now owns slot unloading; the existing delay slot is nop.
.org 0x80060a7c
  nop

; STD_applyHomingMovement
.org 0x8007ac3c
  .word STD_applyHomingMovement

; STD_calculateCosine
.org 0x8007ac54
  .word STD_calculateCosine

; STD_calculatePolarOffset
.org 0x8007abe4
  .word STD_calculatePolarOffset

; STD_calculateSine
.org 0x8007ac4c
  .word STD_calculateSine

; STD_centerTransformOnEntities
.org 0x8007acd4
  .word STD_centerTransformOnEntities

; STD_combineRotations
.org 0x8007acf4
  .word STD_combineRotations

; STD_convertToViewSpace
.org 0x8007ad6c
  .word STD_convertToViewSpace

; STD_copyFromParentTransform
.org 0x8007abec
  .word STD_copyFromParentTransform

; STD_copyTargetEntityPosition
.org 0x8007ab8c
  .word STD_copyTargetEntityPosition

; STD_copyToParentTransform
.org 0x8007ad04
  .word STD_copyToParentTransform

; STD_copyVector
.org 0x8007ac9c
  .word STD_copyVector

; STD_faceTargetEntity
.org 0x8007addc
  .word STD_faceTargetEntity

; STD_getCameraRotation
.org 0x8007ad7c
  .word STD_getCameraRotation

; STD_getScatteredSpawnPosition
.org 0x8007ab6c
  .word STD_getScatteredSpawnPosition

; STD_getSourceBoneTransform
.org 0x8007ad0c
  .word STD_getSourceBoneTransform

; STD_getTargetBoneTransform
.org 0x8007acdc
  .word STD_getTargetBoneTransform

; STD_getVectorEulerAngles
.org 0x8007ac74
  .word STD_getVectorEulerAngles

; STD_getVectorLength
.org 0x8007ac94
  .word STD_getVectorLength

; STD_initializeEFETransform
.org 0x8007ab3c
  .word STD_initializeEFETransform

; STD_interpolateValue
.org 0x8007ac5c
  .word STD_interpolateValue

; STD_interpolateVector
.org 0x8007ab7c
  .word STD_interpolateVector

; STD_maskVectors
.org 0x8007acc4
  .word STD_maskVectors

; STD_normalizeRotationAngles
.org 0x8007ac84
  .word STD_normalizeRotationAngles
.org 0x8007acec
  .word STD_normalizeRotationAngles

; STD_projectPositionToScreen
.org 0x8007abc4
  .word STD_projectPositionToScreen

; STD_rotateShortVector
.org 0x8007ab44
  .word STD_rotateShortVector

; STD_rotateTransformTowardPoint
.org 0x8007ac24
  .word STD_rotateTransformTowardPoint

; STD_rotateVectorByAngles
.org 0x8007ace4
  .word STD_rotateVectorByAngles

; STD_setTransformToBoneMatrix
.org 0x8007ad44
  .word STD_setTransformToBoneMatrix

; STD_setTransformToBoneOffset
.org 0x8007ac04
  .word STD_setTransformToBoneOffset

; STD_setTransformToSourceBone
.org 0x8007ac1c
  .word STD_setTransformToSourceBone

; STD_setTransformToTargetBone
.org 0x8007ab54
  .word STD_setTransformToTargetBone

; STD_steerTransformTowardPoint
.org 0x8007ab84
  .word STD_steerTransformTowardPoint

.close
