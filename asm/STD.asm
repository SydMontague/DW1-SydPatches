.open "work/DIGIMON/STD_REL.BIN",0x80052ae0
.psx

.org 0x800638c8
.area 0x80063cd8-., 0
  .importobj "compiled/STDCombatMoves.lib"
  .notice "STD combat moves space left: " + (0x80063cd8-.) + " bytes"
.endarea

.org 0x80063cd8
.area 0x8006462c-., 0
  .importobj "compiled/STDCombatRules.lib"
  .notice "STD combat rules space left: " + (0x8006462c-.) + " bytes"
.endarea

.org 0x800646f4
.area 0x800647f8-.
  .notice "STD retired stat boost and hit animation space left: " + (0x800647f8-.) + " bytes"
  .fill 0x800647f8-.
.endarea

.org 0x80065118
.area 0x800653ac-.
  .notice "STD retired move eligibility space left: " + (0x800653ac-.) + " bytes"
  .fill 0x800653ac-.
.endarea

.org 0x800658b4
.area 0x80065da8-., 0
  .importobj "compiled/STDCombatMoveExecution.lib"
  .notice "STD move execution space left: " + (0x80065da8-.) + " bytes"
.endarea

; Shared combat sources are emitted only in this owning overlay.
.org 0x8006d168
.area 0x800798ec-., 0
  .importobj "compiled/STDEFEFrame.lib"
  .importobj "compiled/STDEFELifecycle.lib"
  .importobj "compiled/STDEFEParticles.lib"
  .importobj "compiled/STDEFEUVAnimation.lib"
  .importobj "compiled/STDEFESound.lib"
  .importobj "compiled/STDEFESlotScript.lib"
  .importobj "compiled/STDEFEViewCommands.lib"
  .importobj "compiled/STDEFEScreenFade.lib"
  .importobj "compiled/STDEFEAttackCollision.lib"
  .importobj "compiled/STDEFEScreenOverlay.lib"
  .importobj "compiled/STDEFERingTube.lib"
  .importobj "compiled/STDEFERibbon.lib"
  .importobj "compiled/STDEFERadialWaves.lib"
  .importobj "compiled/STDEFEPalette.lib"
  .importobj "compiled/STDEFEModelDraw.lib"
  .importobj "compiled/STDEFEEntityQueries.lib"
  .importobj "compiled/STDEFEBonePosition.lib"
  .importobj "compiled/STDEFEWireframeGrid.lib"
  .importobj "compiled/STDEFEWireframeBox.lib"
  .importobj "compiled/STDEFECameraCommands.lib"
  .importobj "compiled/STDEFEInterpolation.lib"
  .importobj "compiled/STDEFEFixedCamera.lib"
  .importobj "compiled/STDEFELine.lib"
  .importobj "compiled/STDEFEMovement.lib"
  .importobj "compiled/STDEFEVectorArithmetic.lib"
  .importobj "compiled/STDEFEHitEntity.lib"
  .importobj "compiled/STDEFETexturedQuad.lib"
  .importobj "compiled/STDEFEDiscardOperands.lib"
  .importobj "compiled/STDEFEBoneTransform.lib"
  .importobj "compiled/STDEFERotation.lib"
  .importobj "compiled/STDEFETargetCollision.lib"
  .importobj "compiled/STDEFEBoneQuery.lib"
  .importobj "compiled/STDEFEScrollingBackground.lib"
  .importobj "compiled/STDEFETrigonometry.lib"
  .importobj "compiled/STDEFEProjectedSprite.lib"
  .importobj "compiled/STDEFEParticleFlash.lib"
  .importobj "compiled/STDEFEScreenSprite.lib"
  .importobj "compiled/STDEFEParticleCommands.lib"
  .importobj "compiled/STDEFETargetSelection.lib"
  .importobj "compiled/STDEFEModelColor.lib"
  .importobj "compiled/STDEFEEntityTransform.lib"
  .importobj "compiled/STDEFEProjection.lib"
  .importobj "compiled/STDEFEParentTransfer.lib"
  .importobj "compiled/STDEFEVectorGeometry.lib"
  .importobj "compiled/STDEFESubEffect.lib"
  .importobj "compiled/STDEFEAddressOperand.lib"
  .importobj "compiled/STDEFEDispatch.lib"
  .importobj "compiled/STDEFEIndexedOperand.lib"
  .importobj "compiled/STDEFEControl.lib"
  .importobj "compiled/STDEFEOperands.lib"
  .importobj "compiled/STDEFEArithmetic.lib"
  .importobj "compiled/STDEFEInitialize.lib"
  .importobj "compiled/STDEFECompatibility.lib"
  .importobj "compiled/STDEFERandom.lib"
  .importobj "compiled/STDEFEDebug.lib"
  .importobj "compiled/STDEFERun.lib"
  .importobj "compiled/STDStatusEffects.lib"
  .importobj "compiled/STDCombatEffects.lib"
  .notice "STD EFE and combat effects space left: " + (0x800798ec-.) + " bytes"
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

.org 0x8007af54
.area 0x8007b664-.
  .notice "STD retired combat effect tables space left: " + (0x8007b664-.) + " bytes"
  .fill 0x8007b664-.
.endarea

.org 0x8007fc20
.area 0x8007fec4-.
  .notice "STD retired combat effect pools space left: " + (0x8007fec4-.) + " bytes"
  .fill 0x8007fec4-.
.endarea

; STD_applyBuffMove
.org 0x80064924
  jal STD_applyBuffMove

; STD_isMoveUsable
.org 0x8005fa80
  jal STD_isMoveUsable
.org 0x80062c58
  jal STD_isMoveUsable
.org 0x80066ad0
  jal STD_isMoveUsable

; STD_executeMove
.org 0x80061e28
  jal STD_executeMove
.org 0x80061ed8
  jal STD_executeMove
.org 0x80065720
  jal STD_executeMove

; STD_calculateHitChance
.org 0x80064978
  jal STD_calculateHitChance

; STD_calculateDamage
.org 0x80064a64
  jal STD_calculateDamage
.org 0x80064d90
  jal STD_calculateDamage

; STD_handleHitReaction
.org 0x80064b08
  jal STD_handleHitReaction

; STD_applyMoveStatus
.org 0x80064b58
  jal STD_applyMoveStatus

; STD_initializeFinisherAuraModel
.org 0x80056de4
  jal STD_initializeFinisherAuraModel

; STD_addFinisherAura
.org 0x80061dd0
  jal STD_addFinisherAura
.org 0x80065634
  jal STD_addFinisherAura

; STD_removeFinisherAura
.org 0x800649b0
  jal STD_removeFinisherAura

; STD_removeAllFinisherAuras
.org 0x80060a0c
  jal STD_removeAllFinisherAuras

; STD_addFlatBullet
.org 0x8006270c
  jal STD_addFlatBullet

; STD_removeAllFlatBullets
.org 0x80060a1c
  jal STD_removeAllFlatBullets

; STD_initializePoisonBubble
.org 0x80056dec
  jal STD_initializePoisonBubble

; STD_addPoisonEffect
.org 0x8006624c
  jal STD_addPoisonEffect

; STD_removePoisonEffect
.org 0x800663ac
  jal STD_removePoisonEffect

; STD_removeAllPoisonEffects
.org 0x80060a14
  jal STD_removeAllPoisonEffects

; STD_initializeConfusionEffect
.org 0x80056df8
  jal STD_initializeConfusionEffect

; STD_addConfusionEffect
.org 0x8006625c
  jal STD_addConfusionEffect

; STD_removeConfusionEffect
.org 0x800663bc
  jal STD_removeConfusionEffect

; STD_initializeStunEffect
.org 0x80056e04
  jal STD_initializeStunEffect

; STD_addStunEffect
.org 0x80066270
  jal STD_addStunEffect

; STD_removeStunEffect
.org 0x800663cc
  jal STD_removeStunEffect

; STD_removeAllStunEffects
.org 0x80060a04
  jal STD_removeAllStunEffects

; EFE technique compatibility
.org 0x8007ab1c
  .word STD_checkTechCompatibility

; EFE random range and debug output
.org 0x8007ac64
  .word STD_getRandomInRange
.org 0x8007ac6c
  .word STD_printDebugValue

; EFE operand discards
.org 0x8007ab74
  .word STD_discardEFEOperandPair
.org 0x8007ad34
  .word STD_discardEFEOperand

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

; EFE sound and completion subopcodes
.org 0x8007abfc
  .word STD_playEFESound
.org 0x8007ae14
  .word STD_markEFEFinished

; EFE scrolling background and parallax subopcodes
.org 0x8007ac0c
  .word STD_renderScrollingBackground
.org 0x8007ac14
  .word STD_renderParallaxSprites

; EFE textured quad subopcodes
.org 0x8007ad24
  .word STD_render2DTexturedQuad
.org 0x8007ad4c
  .word STD_render3DTexturedQuad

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

; EFE UV animation subopcodes
.org 0x8007ab24
  .word STD_initializeUVAnim
.org 0x8007ac34
  .word STD_getUVAnimTimer

; STD_addCloudEffect
.org 0x8007abb4
  .word STD_addCloudEffect

; STD_addParticleEmitter
.org 0x8007ab9c
  .word STD_addParticleEmitter

; STD_initializeEFEEngine
.org 0x8005f074
  jal STD_initializeEFEEngine

; STD_addSourceEntityParticleFX
.org 0x8007abf4
  .word STD_addSourceEntityParticleFX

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

; STD_loadMoveEFE
.org 0x8005f164
  jal STD_loadMoveEFE

; STD_removeEFEEngine
.org 0x80060a84
  jal STD_removeEFEEngine

; STD_stopEFESubEffect
.org 0x80065dd4
  jal STD_stopEFESubEffect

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

; STD_disableMapLayer
.org 0x8007ae04
  .word STD_disableMapLayer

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

; STD_getViewportDistance
.org 0x8007ada4
  .word STD_getViewportDistance
.org 0x8007ae0c
  .word STD_getViewportDistance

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
