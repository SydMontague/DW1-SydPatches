.open "work/DIGIMON/VS_REL.BIN",0x80052ae0
.psx

.org 0x8005b54c
.area 0x8005b95c-., 0
  .importobj "compiled/VSCombatMoves.lib"
  .notice "VS combat moves space left: " + (0x8005b95c-.) + " bytes"
.endarea

.org 0x8005b95c
.area 0x8005c234-., 0
  .importobj "compiled/VSCombatRules.lib"
  .notice "VS combat rules space left: " + (0x8005c234-.) + " bytes"
.endarea

.org 0x8005c2fc
.area 0x8005c3dc-.
  .notice "VS retired stat boost and hit animation space left: " + (0x8005c3dc-.) + " bytes"
  .fill 0x8005c3dc-.
.endarea

.org 0x8005cb20
.area 0x8005cd64-.
  .notice "VS retired move eligibility space left: " + (0x8005cd64-.) + " bytes"
  .fill 0x8005cd64-.
.endarea

.org 0x8005cef8
.area 0x8005d120-., 0
  .importobj "compiled/VSStartFighterMove.lib"
  .notice "VS move start space left: " + (0x8005d120-.) + " bytes"
.endarea

.org 0x8005d280
.area 0x8005d688-., 0
  .importobj "compiled/VSCombatMoveExecution.lib"
  .notice "VS move execution space left: " + (0x8005d688-.) + " bytes"
.endarea

; Shared combat sources are emitted only in this owning overlay.
.org 0x80063238
.area 0x8006f9bc-., 0
  .importobj "compiled/VSEFEFrame.lib"
  .importobj "compiled/VSEFELifecycle.lib"
  .importobj "compiled/VSEFEParticles.lib"
  .importobj "compiled/VSEFEUVAnimation.lib"
  .importobj "compiled/VSEFESound.lib"
  .importobj "compiled/VSEFESlotScript.lib"
  .importobj "compiled/VSEFEViewCommands.lib"
  .importobj "compiled/VSEFEScreenFade.lib"
  .importobj "compiled/VSEFEAttackCollision.lib"
  .importobj "compiled/VSEFEScreenOverlay.lib"
  .importobj "compiled/VSEFERingTube.lib"
  .importobj "compiled/VSEFERibbon.lib"
  .importobj "compiled/VSEFERadialWaves.lib"
  .importobj "compiled/VSEFEPalette.lib"
  .importobj "compiled/VSEFEModelDraw.lib"
  .importobj "compiled/VSEFEEntityQueries.lib"
  .importobj "compiled/VSEFEBonePosition.lib"
  .importobj "compiled/VSEFEWireframeGrid.lib"
  .importobj "compiled/VSEFEWireframeBox.lib"
  .importobj "compiled/VSEFECameraCommands.lib"
  .importobj "compiled/VSEFEInterpolation.lib"
  .importobj "compiled/VSEFEFixedCamera.lib"
  .importobj "compiled/VSEFELine.lib"
  .importobj "compiled/VSEFEMovement.lib"
  .importobj "compiled/VSEFEVectorArithmetic.lib"
  .importobj "compiled/VSEFEHitEntity.lib"
  .importobj "compiled/VSEFETexturedQuad.lib"
  .importobj "compiled/VSEFEDiscardOperands.lib"
  .importobj "compiled/VSEFEBoneTransform.lib"
  .importobj "compiled/VSEFERotation.lib"
  .importobj "compiled/VSEFETargetCollision.lib"
  .importobj "compiled/VSEFEBoneQuery.lib"
  .importobj "compiled/VSEFEScrollingBackground.lib"
  .importobj "compiled/VSEFETrigonometry.lib"
  .importobj "compiled/VSEFEProjectedSprite.lib"
  .importobj "compiled/VSEFEParticleFlash.lib"
  .importobj "compiled/VSEFEScreenSprite.lib"
  .importobj "compiled/VSEFEParticleCommands.lib"
  .importobj "compiled/VSEFETargetSelection.lib"
  .importobj "compiled/VSEFEModelColor.lib"
  .importobj "compiled/VSEFEEntityTransform.lib"
  .importobj "compiled/VSEFEProjection.lib"
  .importobj "compiled/VSEFEParentTransfer.lib"
  .importobj "compiled/VSEFEVectorGeometry.lib"
  .importobj "compiled/VSEFESubEffect.lib"
  .importobj "compiled/VSEFEAddressOperand.lib"
  .importobj "compiled/VSEFEDispatch.lib"
  .importobj "compiled/VSEFEIndexedOperand.lib"
  .importobj "compiled/VSEFEControl.lib"
  .importobj "compiled/VSEFEOperands.lib"
  .importobj "compiled/VSEFEArithmetic.lib"
  .importobj "compiled/VSEFEInitialize.lib"
  .importobj "compiled/VSEFECompatibility.lib"
  .importobj "compiled/VSEFERandom.lib"
  .importobj "compiled/VSEFEDebug.lib"
  .importobj "compiled/VSEFERun.lib"
  .importobj "compiled/VSStatusEffects.lib"
  .importobj "compiled/VSCombatEffects.lib"
  .notice "VS EFE and combat effects space left: " + (0x8006f9bc-.) + " bytes"
.endarea

.org 0x80070e94
.area 0x80070f34-.
  .notice "VS retired EFE operator table space left: " + (0x80070f34-.) + " bytes"
  .fill 0x80070f34-.
.endarea

.org 0x80070f4c
.area 0x80070f74-.
  .notice "VS retired wireframe edges and radial wave UVs space left: " + (0x80070f74-.) + " bytes"
  .fill 0x80070f74-.
.endarea

.org 0x80070f80
.area 0x80071690-.
  .notice "VS retired combat effect tables space left: " + (0x80071690-.) + " bytes"
  .fill 0x80071690-.
.endarea

.org 0x80072fc0
.area 0x80073264-.
  .notice "VS retired combat effect pools space left: " + (0x80073264-.) + " bytes"
  .fill 0x80073264-.
.endarea

; VS_applyBuffMove
.org 0x8005c508
  jal VS_applyBuffMove

; VS_isMoveUsable
.org 0x8005e4b4
  jal VS_isMoveUsable

; VS_calculateHitChance
.org 0x8005c55c
  jal VS_calculateHitChance

; VS_calculateDamage
.org 0x8005c604
  jal VS_calculateDamage
.org 0x8005c8e4
  jal VS_calculateDamage

; VS_handleHitReaction
.org 0x8005c65c
  jal VS_handleHitReaction

; VS_applyMoveStatus
.org 0x8005c6ac
  jal VS_applyMoveStatus

; VS_initializeFinisherAuraModel
.org 0x80056e24
  jal VS_initializeFinisherAuraModel

; VS_removeFinisherAura
.org 0x8005c590
  jal VS_removeFinisherAura

; VS_initializePoisonBubble
.org 0x80056e2c
  jal VS_initializePoisonBubble

; VS_addPoisonEffect
.org 0x8005dc30
  jal VS_addPoisonEffect

; VS_removePoisonEffect
.org 0x8005dd90
  jal VS_removePoisonEffect

; VS_initializeConfusionEffect
.org 0x80056e38
  jal VS_initializeConfusionEffect

; VS_addConfusionEffect
.org 0x8005dc40
  jal VS_addConfusionEffect

; VS_removeConfusionEffect
.org 0x8005dda0
  jal VS_removeConfusionEffect

; VS_initializeStunEffect
.org 0x80056e44
  jal VS_initializeStunEffect

; VS_addStunEffect
.org 0x8005dc54
  jal VS_addStunEffect

; VS_removeStunEffect
.org 0x8005ddb0
  jal VS_removeStunEffect

; VS__combatMain
.org 0x80058238
  jal VS__combatMain

; VS__runIntro
.org 0x80058228
  jal VS__runIntro

; VS__tickDigimon
.org 0x80056f94
  li.u a2, VS__tickDigimon
.org 0x80056fb0
  li.l a2, VS__tickDigimon
.org 0x8005700c
  li.u a2, VS__tickDigimon
.org 0x80057028
  li.l a2, VS__tickDigimon

; VS__tickVSInput
.org 0x80056e88
  li.u a2, VS__tickVSInput
.org 0x80056e98
  li.l a2, VS__tickVSInput
.org 0x80056ea4
  li.u a2, VS__tickVSInput
.org 0x80056eb0
  li.l a2, VS__tickVSInput

; EFE technique compatibility
.org 0x80070b48
  .word VS_checkTechCompatibility

; EFE random range and debug output
.org 0x80070c90
  .word VS_getRandomInRange
.org 0x80070c98
  .word VS_printDebugValue

; EFE operand discards
.org 0x80070ba0
  .word VS_discardEFEOperandPair
.org 0x80070d60
  .word VS_discardEFEOperand

; VS__tickDigimonAttackSelf
.org 0x8005c82c
  jal VS__tickDigimonAttackSelf

; EFE radial wave, ribbon, ring tube and screen overlay subopcodes
.org 0x80070dd8
  .word VS_renderRadialWaves
.org 0x80070de0
  .word VS_initializeRibbonPoints
.org 0x80070de8
  .word VS_tickRibbonPoints
.org 0x80070df0
  .word VS_renderRibbonStrip
.org 0x80070df8
  .word VS_renderRingTube
.org 0x80070e00
  .word VS_renderScreenOverlay

; EFE sound and completion subopcodes
.org 0x80070c28
  .word VS_playEFESound
.org 0x80070e40
  .word VS_markEFEFinished

; EFE scrolling background and parallax subopcodes
.org 0x80070c38
  .word VS_renderScrollingBackground
.org 0x80070c40
  .word VS_renderParallaxSprites

; EFE textured quad subopcodes
.org 0x80070d50
  .word VS_render2DTexturedQuad
.org 0x80070d78
  .word VS_render3DTexturedQuad

; EFE line subopcode
.org 0x80070d28
  .word VS_renderEFELine

; EFE wireframe subopcodes
.org 0x80070d58
  .word VS_renderWireframeGrid
.org 0x80070d68
  .word VS_renderWireframeBox

; EFE fixed camera subopcodes
.org 0x80070d40
  .word VS_setupFixedCamera
.org 0x80070d48
  .word VS_restoreCameraView

; EFE screen fade subopcode
.org 0x80070e28
  .word VS_renderScreenFade

; EFE sprite drawing subopcodes
.org 0x80070b78
  .word VS_renderCenteredSprite
.org 0x80070be8
  .word VS_renderScreenSprite
.org 0x80070bf8
  .word VS_renderParticleFlashSprite
.org 0x80070c08
  .word VS_renderProjectedSprite

; EFE model color subopcode
.org 0x80070bc0
  .word VS_setEFEModelObjectColor

; EFE UV animation subopcodes
.org 0x80070b50
  .word VS_initializeUVAnim
.org 0x80070c60
  .word VS_getUVAnimTimer

; VS_addCloudEffect
.org 0x80070be0
  .word VS_addCloudEffect

; VS_addParticleEmitter
.org 0x80070bc8
  .word VS_addParticleEmitter

; VS_addSourceEntityParticleFX
.org 0x80070c20
  .word VS_addSourceEntityParticleFX

; VS_applyEFEVariableOperator
.org 0x80070e5c
  .word VS_applyEFEVariableOperator

; EFE palette upload subopcodes
.org 0x80070db8
  .word VS_loadClutColors
.org 0x80070dc8
  .word VS_addClutLoadPrim

; EFE model drawing subopcodes
.org 0x80070b60
  .word VS_drawTMD
.org 0x80070db0
  .word VS_drawTMDYXZ
.org 0x80070dc0
  .word VS_drawTMDScreenSpace

; EFE subeffects and attack collision
.org 0x80070b58
  .word VS_initializeSubEffectInstructions
.org 0x80070b88
  .word VS_addAttackObjectToTarget
.org 0x80070b90
  .word VS_applyDefaultBoxAttackHit
.org 0x80070c58
  .word VS_checkTargetCollision
.org 0x80070e10
  .word VS_applyLineAttackHit
.org 0x80070e18
  .word VS_applyRadiusAttackHit
.org 0x80070e20
  .word VS_applyBoxAttackHit
.org 0x80070e90
  .word VS_spawnSubEffect

; EFE source/target selection and entity queries
.org 0x80070bd0
  .word VS_selectNextTargetEntity
.org 0x80070c00
  .word VS_getTargetDigimonSize
.org 0x80070c70
  .word VS_getSourceDigimonSize
.org 0x80070ca8
  .word VS_findHitEntity
.org 0x80070cb8
  .word VS_setTargetToHitEntity
.org 0x80070da0
  .word VS_selectRandomTargetEntity
.org 0x80070e48
  .word VS_isTargetUnhit

; EFE vector arithmetic subopcodes
.org 0x80070cd0
  .word VS_addVectors
.org 0x80070cd8
  .word VS_subtractVectors
.org 0x80070ce0
  .word VS_multiplyVectors
.org 0x80070ce8
  .word VS_divideVectors
.org 0x80070cf8
  .word VS_shiftVectorsRight
.org 0x80070d80
  .word VS_multiplyVectorByScalar
.org 0x80070d88
  .word VS_divideVectorByScalar
.org 0x80070d90
  .word VS_maskVectorByScalar

; VS_stopEFESubEffect
.org 0x8005d6b4
  jal VS_stopEFESubEffect

; VS_applyHomingMovement
.org 0x80070c68
  .word VS_applyHomingMovement

; VS_calculateCosine
.org 0x80070c80
  .word VS_calculateCosine

; VS_calculatePolarOffset
.org 0x80070c10
  .word VS_calculatePolarOffset

; VS_calculateSine
.org 0x80070c78
  .word VS_calculateSine

; VS_centerTransformOnEntities
.org 0x80070d00
  .word VS_centerTransformOnEntities

; VS_combineRotations
.org 0x80070d20
  .word VS_combineRotations

; VS_convertToViewSpace
.org 0x80070d98
  .word VS_convertToViewSpace

; VS_copyFromParentTransform
.org 0x80070c18
  .word VS_copyFromParentTransform

; VS_copyTargetEntityPosition
.org 0x80070bb8
  .word VS_copyTargetEntityPosition

; VS_copyToParentTransform
.org 0x80070d30
  .word VS_copyToParentTransform

; VS_copyVector
.org 0x80070cc8
  .word VS_copyVector

; VS_disableMapLayer
.org 0x80070e30
  .word VS_disableMapLayer

; VS_faceTargetEntity
.org 0x80070e08
  .word VS_faceTargetEntity

; VS_getCameraRotation
.org 0x80070da8
  .word VS_getCameraRotation

; VS_getScatteredSpawnPosition
.org 0x80070b98
  .word VS_getScatteredSpawnPosition

; VS_getSourceBoneTransform
.org 0x80070d38
  .word VS_getSourceBoneTransform

; VS_getTargetBoneTransform
.org 0x80070d08
  .word VS_getTargetBoneTransform

; VS_getVectorEulerAngles
.org 0x80070ca0
  .word VS_getVectorEulerAngles

; VS_getVectorLength
.org 0x80070cc0
  .word VS_getVectorLength

; VS_getViewportDistance
.org 0x80070dd0
  .word VS_getViewportDistance
.org 0x80070e38
  .word VS_getViewportDistance

; VS_initializeEFETransform
.org 0x80070b68
  .word VS_initializeEFETransform

; VS_interpolateValue
.org 0x80070c88
  .word VS_interpolateValue

; VS_interpolateVector
.org 0x80070ba8
  .word VS_interpolateVector

; VS_maskVectors
.org 0x80070cf0
  .word VS_maskVectors

; VS_normalizeRotationAngles
.org 0x80070cb0
  .word VS_normalizeRotationAngles
.org 0x80070d18
  .word VS_normalizeRotationAngles

; VS_projectPositionToScreen
.org 0x80070bf0
  .word VS_projectPositionToScreen

; VS_rotateShortVector
.org 0x80070b70
  .word VS_rotateShortVector

; VS_rotateTransformTowardPoint
.org 0x80070c50
  .word VS_rotateTransformTowardPoint

; VS_rotateVectorByAngles
.org 0x80070d10
  .word VS_rotateVectorByAngles

; VS_setTransformToBoneMatrix
.org 0x80070d70
  .word VS_setTransformToBoneMatrix

; VS_setTransformToBoneOffset
.org 0x80070c30
  .word VS_setTransformToBoneOffset

; VS_setTransformToSourceBone
.org 0x80070c48
  .word VS_setTransformToSourceBone

; VS_setTransformToTargetBone
.org 0x80070b80
  .word VS_setTransformToTargetBone

; VS_steerTransformTowardPoint
.org 0x80070bb0
  .word VS_steerTransformTowardPoint

.close

.open "work/DIGIMON/SLUS_010.32",0x80090000
.psx

.org 0x80111b9c
  jal VS__initialize
  
.close
