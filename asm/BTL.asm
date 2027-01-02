.open "work/DIGIMON/BTL_REL.BIN",0x80052ae0
.psx

.org 0x8005b7d4
.area 0x8005bdd8-., 0
  .importobj "compiled/BTLCombatMoves.lib"
  .notice "BTL combat moves space left: " + (0x8005bdd8-.) + " bytes"
.endarea

.org 0x8005beb8
.area 0x8005c644-., 0
  .importobj "compiled/BTLCombatRules.lib"
  .notice "BTL combat rules space left: " + (0x8005c644-.) + " bytes"
.endarea

.org 0x8005c70c
.area 0x8005c798-.
  .notice "BTL retired hit animation space left: " + (0x8005c798-.) + " bytes"
  .fill 0x8005c798-.
.endarea

.org 0x8005cf3c
.area 0x8005cfb4-.
  .notice "BTL retired stat boost space left: " + (0x8005cfb4-.) + " bytes"
  .fill 0x8005cfb4-.
.endarea

.org 0x8005d374
.area 0x8005d608-.
  .notice "BTL retired move eligibility space left: " + (0x8005d608-.) + " bytes"
  .fill 0x8005d608-.
.endarea

.org 0x8005d9fc
.area 0x8005de70-., 0
  .importobj "compiled/BTLCombatMoveExecution.lib"
  .notice "BTL move execution space left: " + (0x8005de70-.) + " bytes"
.endarea

; Shared combat sources are emitted only in this owning overlay.
.org 0x80064a80
.area 0x80072d60-., 0
  .importobj "compiled/BTLEFEFrame.lib"
  .importobj "compiled/BTLEFELifecycle.lib"
  .importobj "compiled/BTLEFEParticles.lib"
  .importobj "compiled/BTLEFEUVAnimation.lib"
  .importobj "compiled/BTLEFESound.lib"
  .importobj "compiled/BTLEFESlotScript.lib"
  .importobj "compiled/BTLEFEViewCommands.lib"
  .importobj "compiled/BTLEFEScreenFade.lib"
  .importobj "compiled/BTLEFEAttackCollision.lib"
  .importobj "compiled/BTLEFEScreenOverlay.lib"
  .importobj "compiled/BTLEFERingTube.lib"
  .importobj "compiled/BTLEFERibbon.lib"
  .importobj "compiled/BTLEFERadialWaves.lib"
  .importobj "compiled/BTLEFEPalette.lib"
  .importobj "compiled/BTLEFEModelDraw.lib"
  .importobj "compiled/BTLEFEEntityQueries.lib"
  .importobj "compiled/BTLEFEBonePosition.lib"
  .importobj "compiled/BTLEFEWireframeGrid.lib"
  .importobj "compiled/BTLEFEWireframeBox.lib"
  .importobj "compiled/BTLEFECameraCommands.lib"
  .importobj "compiled/BTLEFEFixedCamera.lib"
  .importobj "compiled/BTLEFEInterpolation.lib"
  .importobj "compiled/BTLEFELine.lib"
  .importobj "compiled/BTLEFEMovement.lib"
  .importobj "compiled/BTLEFEVectorArithmetic.lib"
  .importobj "compiled/BTLEFEHitEntity.lib"
  .importobj "compiled/BTLEFETexturedQuad.lib"
  .importobj "compiled/BTLEFEDiscardOperands.lib"
  .importobj "compiled/BTLEFEBoneTransform.lib"
  .importobj "compiled/BTLEFERotation.lib"
  .importobj "compiled/BTLEFETargetCollision.lib"
  .importobj "compiled/BTLEFEBoneQuery.lib"
  .importobj "compiled/BTLEFEScrollingBackground.lib"
  .importobj "compiled/BTLEFETrigonometry.lib"
  .importobj "compiled/BTLEFEProjectedSprite.lib"
  .importobj "compiled/BTLEFEParticleFlash.lib"
  .importobj "compiled/BTLEFEScreenSprite.lib"
  .importobj "compiled/BTLEFEParticleCommands.lib"
  .importobj "compiled/BTLEFETargetSelection.lib"
  .importobj "compiled/BTLEFEModelColor.lib"
  .importobj "compiled/BTLEFEEntityTransform.lib"
  .importobj "compiled/BTLEFEProjection.lib"
  .importobj "compiled/BTLEFEParentTransfer.lib"
  .importobj "compiled/BTLEFEVectorGeometry.lib"
  .importobj "compiled/BTLEFESubEffect.lib"
  .importobj "compiled/BTLEFEAddressOperand.lib"
  .importobj "compiled/BTLEFEDispatch.lib"
  .importobj "compiled/BTLEFEIndexedOperand.lib"
  .importobj "compiled/BTLEFEControl.lib"
  .importobj "compiled/BTLEFEOperands.lib"
  .importobj "compiled/BTLEFEArithmetic.lib"
  .importobj "compiled/BTLEFEInitialize.lib"
  .importobj "compiled/BTLEFECompatibility.lib"
  .importobj "compiled/BTLEFERandom.lib"
  .importobj "compiled/BTLEFEDebug.lib"
  .importobj "compiled/BTLEFERun.lib"
  .importobj "compiled/BTLStatusEffects.lib"
  .importobj "compiled/BTLCombatEffects.lib"
  .importobj "compiled/BTLItemEffects.lib"
  .notice "BTL EFE and combat effects space left: " + (0x80072d60-.) + " bytes"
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

.org 0x80073738
.area 0x80073e54-.
  .notice "BTL retired combat effect tables space left: " + (0x80073e54-.) + " bytes"
  .fill 0x80073e54-.
.endarea

.org 0x80075040
.area 0x80075f78-.
  .notice "BTL retired combat effect pools space left: " + (0x80075f78-.) + " bytes"
  .fill 0x80075f78-.
.endarea

; BTL_applyBuffMove
.org 0x8005c8d8
  jal BTL_applyBuffMove

; BTL_isMoveUsable
.org 0x80057fc4
  jal BTL_isMoveUsable
.org 0x8005b0f0
  jal BTL_isMoveUsable
.org 0x8005eed8
  jal BTL_isMoveUsable

; BTL_executeMove
.org 0x8005a260
  jal BTL_executeMove
.org 0x8005a310
  jal BTL_executeMove
.org 0x8005d95c
  jal BTL_executeMove

; BTL_calculateHitChance
.org 0x8005c92c
  jal BTL_calculateHitChance

; BTL_calculateDamage
.org 0x8005c9cc
  jal BTL_calculateDamage
.org 0x8005cd00
  jal BTL_calculateDamage

; BTL_handleHitReaction
.org 0x8005ca78
  jal BTL_handleHitReaction

; BTL_applyMoveStatus
.org 0x8005cac8
  jal BTL_applyMoveStatus

; BTL_removeAllBuffRingsEffects
.org 0x80058fc0
  jal BTL_removeAllBuffRingsEffects

; BTL_removeAllBuffDiskEffects
.org 0x80058fc8
  jal BTL_removeAllBuffDiskEffects

; BTL_removeAllItemParticles
.org 0x80058fd0
  jal BTL_removeAllItemParticles

; BTL_addBuffRingsEffect
.org 0x8005eda8
  jal BTL_addBuffRingsEffect

; BTL_addFinisherAura
.org 0x8005a208
  jal BTL_addFinisherAura
.org 0x8005d890
  jal BTL_addFinisherAura

; BTL_removeFinisherAura
.org 0x800579d0
  jal BTL_removeFinisherAura
.org 0x8005c964
  jal BTL_removeFinisherAura

; BTL_removeAllFinisherAuras
.org 0x80058fa8
  jal BTL_removeAllFinisherAuras

; BTL_addFlatBullet
.org 0x8005ab0c
  jal BTL_addFlatBullet

; BTL_removeAllFlatBullets
.org 0x80058fe8
  jal BTL_removeAllFlatBullets

; BTL_addPoisonEffect
.org 0x8005e408
  jal BTL_addPoisonEffect

; BTL_removePoisonEffect
.org 0x8005e568
  jal BTL_removePoisonEffect

; BTL_removeAllPoisonEffects
.org 0x80058fb0
  jal BTL_removeAllPoisonEffects

; BTL_addConfusionEffect
.org 0x8005e418
  jal BTL_addConfusionEffect

; BTL_removeConfusionEffect
.org 0x8005e578
  jal BTL_removeConfusionEffect

; BTL_addStunEffect
.org 0x8005e42c
  jal BTL_addStunEffect

; BTL_removeStunEffect
.org 0x8005e588
  jal BTL_removeStunEffect

; BTL_removeAllStunEffects
.org 0x80058fb8
  jal BTL_removeAllStunEffects

; EFE technique compatibility
.org 0x80073300
  .word BTL_checkTechCompatibility

; EFE random range and debug output
.org 0x80073448
  .word BTL_getRandomInRange
.org 0x80073450
  .word BTL_printDebugValue

; EFE operand discards
.org 0x80073358
  .word BTL_discardEFEOperandPair
.org 0x80073518
  .word BTL_discardEFEOperand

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

; EFE sound and completion subopcodes
.org 0x800733e0
  .word BTL_playEFESound
.org 0x800735f8
  .word BTL_markEFEFinished

; EFE scrolling background and parallax subopcodes
.org 0x800733f0
  .word BTL_renderScrollingBackground
.org 0x800733f8
  .word BTL_renderParallaxSprites

; EFE textured quad subopcodes
.org 0x80073508
  .word BTL_render2DTexturedQuad
.org 0x80073530
  .word BTL_render3DTexturedQuad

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

; EFE UV animation subopcodes
.org 0x80073308
  .word BTL_initializeUVAnim
.org 0x80073418
  .word BTL_getUVAnimTimer

; BTL_addCloudEffect
.org 0x80073398
  .word BTL_addCloudEffect

; BTL_addParticleEmitter
.org 0x80073380
  .word BTL_addParticleEmitter

; BTL_addSourceEntityParticleFX
.org 0x800733d8
  .word BTL_addSourceEntityParticleFX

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

; BTL_removeEFEEngine
.org 0x80059050
  jal BTL_removeEFEEngine

; BTL_stopEFESubEffect
.org 0x8005de9c
  jal BTL_stopEFESubEffect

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

; BTL_disableMapLayer
.org 0x800735e8
  .word BTL_disableMapLayer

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

; BTL_getViewportDistance
.org 0x80073588
  .word BTL_getViewportDistance
.org 0x800735f0
  .word BTL_getViewportDistance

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
