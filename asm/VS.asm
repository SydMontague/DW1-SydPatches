.open "work/DIGIMON/VS_REL.BIN",0x80052ae0
.psx

; Shared EFE source is emitted only in this owning overlay.
.org 0x80063238
.area 0x800635c4-.
  .importobj "compiled/VSEFEFrame.lib"
  .notice "VS EFE tick/render space left: " + (0x800635c4-.) + " bytes"
  .fill 0x800635c4-.
.endarea

; Keep the vanilla sound clear function before the replacement stop operation.
.org 0x80063600
.area 0x80064950-.
  .importobj "compiled/VSEFESound.lib"
  .importobj "compiled/VSEFELifecycle.lib"
  .importobj "compiled/VSEFEParticles.lib"
  .importobj "compiled/VSEFEUVAnimation.lib"
  .notice "VS EFE sound, lifecycle, particles and UV animation space left: " + (0x80064950-.) + " bytes"
  .fill 0x80064950-.
.endarea

.org 0x800649cc
.area 0x80064a54-.
  .importobj "compiled/VSEFESlotScript.lib"
  .notice "VS EFE slot script space left: " + (0x80064a54-.) + " bytes"
  .fill 0x80064a54-.
.endarea

.org 0x80064bbc
.area 0x80064c08-.
  .notice "VS EFE retired isTargetUnhit space left: " + (0x80064c08-.) + " bytes"
  .fill 0x80064c08-.
.endarea

.org 0x80064c50
.area 0x80064c6c-.
  .importobj "compiled/VSEFEScreenFade.lib"
  .notice "VS EFE screen fade space left: " + (0x80064c6c-.) + " bytes"
  .fill 0x80064c6c-.
.endarea

.org 0x80064c6c
.area 0x8006564c-.
  .importobj "compiled/VSEFEAttackCollision.lib"
  .importobj "compiled/VSEFEScreenOverlay.lib"
  .notice "VS EFE attack collision and screen overlay space left: " + (0x8006564c-.) + " bytes"
  .fill 0x8006564c-.
.endarea

.org 0x8006564c
.area 0x80066b10-.
  .importobj "compiled/VSEFERingTube.lib"
  .importobj "compiled/VSEFERibbon.lib"
  .importobj "compiled/VSEFERadialWaves.lib"
  .notice "VS EFE ring tube, ribbon and radial waves space left: " + (0x80066b10-.) + " bytes"
  .fill 0x80066b10-.
.endarea

.org 0x80066b30
.area 0x80067500-.
  .importobj "compiled/VSEFEPalette.lib"
  .importobj "compiled/VSEFEModelDraw.lib"
  .importobj "compiled/VSEFEEntityQueries.lib"
  .importobj "compiled/VSEFEBonePosition.lib"
  .notice "VS EFE palettes, model drawing, entity queries and bone positioning space left: " + (0x80067500-.) + " bytes"
  .fill 0x80067500-.
.endarea

.org 0x800677ec
.area 0x80067d28-.
  .importobj "compiled/VSEFEWireframeGrid.lib"
  .notice "VS EFE wireframe grid space left: " + (0x80067d28-.) + " bytes"
  .fill 0x80067d28-.
.endarea

.org 0x80067d3c
.area 0x80068004-.
  .importobj "compiled/VSEFEWireframeBox.lib"
  .notice "VS EFE wireframe box space left: " + (0x80068004-.) + " bytes"
  .fill 0x80068004-.
.endarea

.org 0x800683c0
.area 0x800684ec-.
  .importobj "compiled/VSEFECameraCommands.lib"
  .notice "VS EFE fixed camera space left: " + (0x800684ec-.) + " bytes"
  .fill 0x800684ec-.
.endarea

.org 0x800684ec
.area 0x800686a8-.
  .importobj "compiled/VSEFEInterpolation.lib"
  .importobj "compiled/VSEFEFixedCamera.lib"
  .notice "VS EFE interpolation and fixed view space left: " + (0x800686a8-.) + " bytes"
  .fill 0x800686a8-.
.endarea

.org 0x800686a8
.area 0x800688e8-.
  .importobj "compiled/VSEFELine.lib"
  .notice "VS EFE line space left: " + (0x800688e8-.) + " bytes"
  .fill 0x800688e8-.
.endarea

.org 0x800688e8
.area 0x80069334-.
  .importobj "compiled/VSEFEMovement.lib"
  .importobj "compiled/VSEFEVectorArithmetic.lib"
  .importobj "compiled/VSEFEHitEntity.lib"
  .notice "VS EFE movement, vector arithmetic and hit queries space left: " + (0x80069334-.) + " bytes"
  .fill 0x80069334-.
.endarea

.org 0x800693b0
.area 0x80069db8-.
  .importobj "compiled/VSEFEBoneTransform.lib"
  .importobj "compiled/VSEFERotation.lib"
  .importobj "compiled/VSEFETargetCollision.lib"
  .importobj "compiled/VSEFEBoneQuery.lib"
  .notice "VS EFE bone transforms, rotation and target collision space left: " + (0x80069db8-.) + " bytes"
  .fill 0x80069db8-.
.endarea

.org 0x8006a474
.area 0x8006a59c-.
  .notice "VS EFE retired setTransformToBoneOffset space left: " + (0x8006a59c-.) + " bytes"
  .fill 0x8006a59c-.
.endarea

.org 0x8006a688
.area 0x8006b04c-.
  .importobj "compiled/VSEFETrigonometry.lib"
  .importobj "compiled/VSEFEProjectedSprite.lib"
  .importobj "compiled/VSEFEParticleFlash.lib"
  .importobj "compiled/VSEFEScreenSprite.lib"
  .notice "VS EFE trigonometry and sprites space left: " + (0x8006b04c-.) + " bytes"
  .fill 0x8006b04c-.
.endarea

.org 0x8006b0a4
.area 0x8006b738-.
  .importobj "compiled/VSEFETargetSelection.lib"
  .importobj "compiled/VSEFEModelColor.lib"
  .importobj "compiled/VSEFEEntityTransform.lib"
  .importobj "compiled/VSEFEProjection.lib"
  .notice "VS EFE target selection, model color, entity transforms and projection space left: " + (0x8006b738-.) + " bytes"
  .fill 0x8006b738-.
.endarea

.org 0x8006b75c
.area 0x8006bfa8-.
  .importobj "compiled/VSEFEParentTransfer.lib"
  .importobj "compiled/VSEFEVectorGeometry.lib"
  .notice "VS EFE parent transfers and vector geometry space left: " + (0x8006bfa8-.) + " bytes"
  .fill 0x8006bfa8-.
.endarea

.org 0x8006c040
.area 0x8006cdf8-.
  .importobj "compiled/VSEFESubEffect.lib"
  .importobj "compiled/VSEFEAddressOperand.lib"
  .importobj "compiled/VSEFEDispatch.lib"
  .importobj "compiled/VSEFEIndexedOperand.lib"
  .importobj "compiled/VSEFEControl.lib"
  .importobj "compiled/VSEFEOperands.lib"
  .importobj "compiled/VSEFEArithmetic.lib"
  .importobj "compiled/VSEFEInitialize.lib"
  .notice "VS EFE subeffects, interpreter and initialization space left: " + (0x8006cdf8-.) + " bytes"
  .fill 0x8006cdf8-.
.endarea

.org 0x8006cf14
.area 0x8006d190-.
  .notice "VS retired parallel lines space left: " + (0x8006d190-.) + " bytes"
  .fill 0x8006d190-.
.endarea

.org 0x8006d218
.area 0x8006d394-.
  .importobj "compiled/VSEFERun.lib"
  .notice "VS EFERun space left: " + (0x8006d394-.) + " bytes"
  .fill 0x8006d394-.
.endarea

.org 0x8006e624
.area 0x8006e6d4-.
  .notice "VS retired aura model coloring space left: " + (0x8006e6d4-.) + " bytes"
  .fill 0x8006e6d4-.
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

; VS_initializeFinisherAuraModel
.org 0x8006f034
  jal VS_setTMDObjectColor
.org 0x8006f044
  jal VS_setTMDObjectColor
.org 0x8006f054
  jal VS_setTMDObjectColor
.org 0x8006f064
  jal VS_setTMDObjectColor
.org 0x8006f074
  jal VS_setTMDObjectColor

; EFE UV animation subopcodes
.org 0x80070b50
  .word VS_initializeUVAnim
.org 0x80070c60
  .word VS_getUVAnimTimer

; VS_addParticleEmitter
.org 0x80070bc8
  .word VS_addParticleEmitter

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

; VS_loadNextEFEFile
.org 0x800649ac
  jal VS_loadNextEFEFile

; VS_runEFESlotScript
.org 0x80064ab4
  jal VS_runEFESlotScript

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
