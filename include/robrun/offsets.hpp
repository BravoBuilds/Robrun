#pragma once

#include <cstddef>
#include <cstdint>

namespace robrun::build {
struct ModuleInfo {
    std::uintptr_t image_size;
    std::uint32_t timestamp;
};

inline constexpr ModuleInfo GameAssembly{0x08FF3000, 0x6AFC1686};
inline constexpr ModuleInfo UnityPlayer{0x02426000, 0x6A28669F};
} // namespace robrun::build

namespace robrun::offsets {

// Static/global offsets (relative to UnityPlayer.dll unless noted otherwise).
namespace global {
inline constexpr std::uintptr_t GameObjectManager = 0x2230768;
}

// Object field offsets. These are not RVAs or absolute addresses.
namespace field {
namespace Core {
namespace BattleModel {
inline constexpr std::uintptr_t PlayerRotationInput = 0x40;
inline constexpr std::uintptr_t BattleEntitiesModel = 0x90;
inline constexpr std::uintptr_t AimTargetModel = 0x198;
inline constexpr std::uintptr_t BattleCameraModel = 0x358;
inline constexpr std::uintptr_t BattleCharacterSlotsModel = 0x4D0;
inline constexpr std::uintptr_t WorldEntitiesModel = 0x518;
inline constexpr std::uintptr_t VoiceChatBattleRoomModel = 0x630;
}
namespace Game { inline constexpr std::uintptr_t StartGameProcessor = 0x98; }
namespace GameModel { inline constexpr std::uintptr_t BattleModel = 0x10; }
namespace GlobalModel { inline constexpr std::uintptr_t SensitivityModel = 0x58; }
namespace UnityEntry { inline constexpr std::uintptr_t Game = 0x28; }
} // namespace Core

namespace Camera {
namespace AimTargetModel {
inline constexpr std::uintptr_t CharacterId = 0x10;
inline constexpr std::uintptr_t TargetType = 0x14; // 3 = character
}
namespace BattleAimTargetUpdater {
inline constexpr std::uintptr_t BattleEntitiesModel = 0x30;
inline constexpr std::uintptr_t PlayerRotationInput = 0x38;
inline constexpr std::uintptr_t CinemachineBrain = 0x48;
}
namespace BattleCameraModel { inline constexpr std::uintptr_t LookAtCameraOrientation = 0x2C; }
namespace CameraState {
inline constexpr std::uintptr_t FieldOfView = 0xB0;
inline constexpr std::uintptr_t Dutch = 0xC0;
inline constexpr std::uintptr_t RawPosition = 0xFC;
inline constexpr std::uintptr_t RawOrientation = 0x108;
inline constexpr std::uintptr_t PositionCorrection = 0x128;
inline constexpr std::uintptr_t OrientationCorrection = 0x134;
}
namespace CinemachineBrain { inline constexpr std::uintptr_t ActiveCameraPreviousFrame = 0xA0; }
namespace CinemachineVirtualCamera { inline constexpr std::uintptr_t Lens = 0xB8; }
namespace PlayerRotationInputModel {
inline constexpr std::uintptr_t Yaw = 0x10;
inline constexpr std::uintptr_t Pitch = 0x14;
}
namespace SensitivityModel {
inline constexpr std::uintptr_t PlayerPreferenceValue = 0x10;
inline constexpr std::uintptr_t PlayerPreferenceAimValue = 0x14;
}
} // namespace Camera

namespace Entities {
namespace BattleCharacterCommonData { inline constexpr std::uintptr_t ItemInHands = 0xB8; }
namespace BattleCharacterModel {
inline constexpr std::uintptr_t LookDirection = 0x70;
inline constexpr std::uintptr_t SkeletonModel = 0x138;
inline constexpr std::uintptr_t InVehicleModel = 0x1C8;
inline constexpr std::uintptr_t StateModel = 0x1E0;
}
namespace BattleCharacterStateModel { inline constexpr std::uintptr_t CharacterHiddenStateModel = 0x20; }
namespace BattleEntitiesModel {
inline constexpr std::uintptr_t Models = 0x50;
inline constexpr std::uintptr_t WorldEntitiesModel = 0x60;
inline constexpr std::uintptr_t CharacterSlotModel = 0x80;
inline constexpr std::uintptr_t GlobalModel = 0xB0;
}
namespace BattleEntitiesUpdater {
inline constexpr std::uintptr_t BattleEntitiesModel = 0x18;
inline constexpr std::uintptr_t BattleModel = 0x70;
inline constexpr std::uintptr_t CharacterEntityViews = 0x110;
inline constexpr std::uintptr_t CarEntityViews = 0x118;
inline constexpr std::uintptr_t HelicopterEntityViews = 0x120;
}
namespace BattleScreensUpdater { inline constexpr std::uintptr_t Updaters = 0x28; }
namespace BattleScreenUpdater { inline constexpr std::uintptr_t Updater = 0x18; }
namespace BattleUpdater { inline constexpr std::uintptr_t BattleEntitiesUpdater = 0x90; }
namespace CharacterHideObjectStateModel { inline constexpr std::uintptr_t HideObjectEntityIdData = 0x10; }
namespace CompositeUpdater { inline constexpr std::uintptr_t Updaters = 0x10; }
namespace InVehicleModel {
inline constexpr std::uintptr_t EntityId = 0x10;
inline constexpr std::uintptr_t VehicleType = 0x20;
}
namespace LookDirectionModel {
inline constexpr std::uintptr_t Value = 0x10;
inline constexpr std::uintptr_t Yaw = 0x1C;
inline constexpr std::uintptr_t Pitch = 0x20;
}
namespace ScreenManager { inline constexpr std::uintptr_t CurrentUpdater = 0x50; }
namespace StartGameProcessor { inline constexpr std::uintptr_t ScreenManager = 0x20; }
} // namespace Entities

namespace World {
namespace ContainerModel { inline constexpr std::uintptr_t PositionModel = 0x28; }
namespace DoorModel {
inline constexpr std::uintptr_t State = 0x30;
inline constexpr std::uintptr_t Position = 0x38;
}
namespace DoorStateModel { inline constexpr std::uintptr_t State = 0x10; }
namespace HideObjectModel {
inline constexpr std::uintptr_t EntityId = 0x10;
inline constexpr std::uintptr_t Description = 0x18;
}
namespace InteractPositionModel {
inline constexpr std::uintptr_t X = 0x10;
inline constexpr std::uintptr_t Y = 0x14;
inline constexpr std::uintptr_t Z = 0x18;
}
namespace LocationHideObjectDescription {
inline constexpr std::uintptr_t EntityId = 0x20;
inline constexpr std::uintptr_t Position = 0x30;
inline constexpr std::uintptr_t Orientation = 0x3C;
inline constexpr std::uintptr_t InteractPoint = 0x4C;
}
namespace LootModel { inline constexpr std::uintptr_t InteractPositionModel = 0x28; }
namespace PositionModel {
inline constexpr std::uintptr_t X = 0x10;
inline constexpr std::uintptr_t Y = 0x14;
inline constexpr std::uintptr_t Z = 0x18;
}
namespace VehicleLootModel { inline constexpr std::uintptr_t InteractPositionModel = 0x28; }
namespace WorldEntitiesModel {
inline constexpr std::uintptr_t Containers = 0x20;
inline constexpr std::uintptr_t Loots = 0x38;
inline constexpr std::uintptr_t VehicleLoots = 0x40;
inline constexpr std::uintptr_t Doors = 0x48;
inline constexpr std::uintptr_t Cars = 0x60;
inline constexpr std::uintptr_t Helicopters = 0x68;
inline constexpr std::uintptr_t HideObjects = 0x1B0;
}
} // namespace World

namespace Vehicles {
namespace CarControlOwnerModel { inline constexpr std::uintptr_t Driver = 0x18; }
namespace CarDescription {
inline constexpr std::uintptr_t Physics = 0xD0;
inline constexpr std::uintptr_t Handling = 0xD8;
}
namespace CarHandling {
inline constexpr std::uintptr_t ForwardMaxVelocity = 0x10;
inline constexpr std::uintptr_t AccelerationWindowMaxVelocity = 0x34;
inline constexpr std::uintptr_t HandBreakAcceleration = 0x40;
}
namespace CarModel {
inline constexpr std::uintptr_t Id = 0x10;
inline constexpr std::uintptr_t OwnerRole = 0x48;
inline constexpr std::uintptr_t ControlOwner = 0x50;
inline constexpr std::uintptr_t Description = 0x78;
inline constexpr std::uintptr_t TireFrictionSettings = 0x88;
inline constexpr std::uintptr_t SteeringSettings = 0x90;
inline constexpr std::uintptr_t TransmissionSettings = 0x98;
inline constexpr std::uintptr_t Transform = 0xC0;
inline constexpr std::uintptr_t Seats = 0xE0;
}
namespace CarPhysics {
inline constexpr std::uintptr_t GravityForce = 0x30;
inline constexpr std::uintptr_t DownForceCoefficient = 0x44;
}
namespace CarSteeringDescription {
inline constexpr std::uintptr_t MaxSteeringAngle = 0x20;
inline constexpr std::uintptr_t SteeringAngleChangeSpeed = 0x30;
}
namespace CarTireFrictionDescription {
inline constexpr std::uintptr_t FwFrictionStiffness = 0x30;
inline constexpr std::uintptr_t BwFrictionStiffness = 0x48;
}
namespace CarTransmissionDescription {
inline constexpr std::uintptr_t DriveForceAcceleration = 0x28;
inline constexpr std::uintptr_t BrakeForceAcceleration = 0x30;
}
namespace HelicopterModel {
inline constexpr std::uintptr_t Id = 0x10;
inline constexpr std::uintptr_t Description = 0x48;
inline constexpr std::uintptr_t Transform = 0x70;
inline constexpr std::uintptr_t Seats = 0x90;
inline constexpr std::uintptr_t OwnerRole = 0xE8;
}
namespace VehicleSeatData {
inline constexpr std::uintptr_t Occupied = 0x20;
inline constexpr std::uintptr_t EntityId = 0x28;
}
namespace VehicleSeatsModel { inline constexpr std::uintptr_t Data1 = 0x10; }
} // namespace Vehicles

namespace Voice {
namespace BattleCharacterSlotData {
inline constexpr std::uintptr_t EntityId = 0x20;
inline constexpr std::uintptr_t Nickname = 0x30;
inline constexpr std::uintptr_t EOSProductUserId = 0x40;
}
namespace BattleCharacterSlotModel {
inline constexpr std::uintptr_t Data1 = 0x10;
inline constexpr std::uintptr_t Description = 0x18;
}
namespace BattleCharacterSlotsModel { inline constexpr std::uintptr_t Slots = 0x10; }
namespace VoiceChatBattleParticipantModel {
inline constexpr std::uintptr_t SlotDescription = 0x38;
inline constexpr std::uintptr_t HideObjectEntityId = 0x64;
}
namespace VoiceChatParticipantsModel { inline constexpr std::uintptr_t ParticipantStringIdToModels = 0x18; }
namespace VoiceChatRoomModel { inline constexpr std::uintptr_t ParticipantsModel = 0x38; }
namespace VoiceChatRoomParticipantModel {
inline constexpr std::uintptr_t ProductUserIdString = 0x18;
inline constexpr std::uintptr_t IsSpeaking = 0x21;
}
} // namespace Voice
} // namespace field

// Function RVAs, relative to the owning module listed in the comment.
namespace rva {
namespace UnityPlayer {
inline constexpr std::uintptr_t BrainPushCallProcessActiveCamera = 0xDCFA68;
inline constexpr std::uintptr_t PushStateToUnityCamera = 0xDCFAF0;
inline constexpr std::uintptr_t BrainOutputCamera = 0xDD1780;
inline constexpr std::uintptr_t CursorLockAdd = 0xF15C00;
inline constexpr std::uintptr_t CursorLockRemove = 0xF15C70;
}
namespace GameAssembly {
inline constexpr std::uintptr_t PlayerRotationInputModelSetRotation = 0xC4A800;
inline constexpr std::uintptr_t RaycastDirection = 0x48A1EB0;
inline constexpr std::uintptr_t RaycastHitPosition = 0x48A1F80;

inline constexpr std::uintptr_t CameraGetFieldOfView = 0x61F3340;
inline constexpr std::uintptr_t CameraGetClearColour = 0x61F26E0;
inline constexpr std::uintptr_t CameraGetClearFlags = 0x61F2AE0;
inline constexpr std::uintptr_t CameraSetClearColour = 0x61F5DB0;
inline constexpr std::uintptr_t CameraSetClearFlags = 0x61F6100;
inline constexpr std::uintptr_t FogGet = 0x6223D40;
inline constexpr std::uintptr_t SunObject = 0x6224060;
inline constexpr std::uintptr_t FogSet = 0x62246F0;
inline constexpr std::uintptr_t SkyboxGetMaterial = 0x62252D0;
inline constexpr std::uintptr_t SkyboxSetMaterial = 0x6225B30;
inline constexpr std::uintptr_t LightGetIntensity = 0x62381A0;
inline constexpr std::uintptr_t LightSetIntensity = 0x6239FB0;

inline constexpr std::uintptr_t MaterialHasProperty = 0x6241600;
inline constexpr std::uintptr_t MaterialSetTexture = 0x6245340;
inline constexpr std::uintptr_t MaterialGetShader = 0x62468F0;
inline constexpr std::uintptr_t MeshRecalculateBounds = 0x6253110;
inline constexpr std::uintptr_t MeshClear = 0x625AE60;
inline constexpr std::uintptr_t MeshSetVertices = 0x625C4E0;
inline constexpr std::uintptr_t MeshSetTriangles = 0x625C670;
inline constexpr std::uintptr_t MeshSetUv = 0x625CA70;
inline constexpr std::uintptr_t MeshSetNormals = 0x625CBA0;
inline constexpr std::uintptr_t TextureConstructor = 0x6275720;
inline constexpr std::uintptr_t ImageLoadSprite = 0x630F7A0;

inline constexpr std::uintptr_t TransformSetLook = 0x452BC60;
inline constexpr std::uintptr_t GetBoolProperty = 0x6226280;
inline constexpr std::uintptr_t RendererEnableDisable = 0x6227000;
inline constexpr std::uintptr_t GetRefVariant = 0x6229FC0;
inline constexpr std::uintptr_t SetRefVariantA = 0x6245C20;
inline constexpr std::uintptr_t SetRefVariantB = 0x6248D60;
inline constexpr std::uintptr_t GameObjectGetChild = 0x6290490;
inline constexpr std::uintptr_t ComponentGetRef = 0x6290D90;
inline constexpr std::uintptr_t ParentGetRef = 0x6290F10;
inline constexpr std::uintptr_t GameObjectAddComponent = 0x6298EB0;
inline constexpr std::uintptr_t GameObjectGetChildren = 0x629AC00;
inline constexpr std::uintptr_t SetRef = 0x629CAD0;
inline constexpr std::uintptr_t GetRef = 0x629D580;
inline constexpr std::uintptr_t GameObjectSetActive = 0x62A0DC0;
inline constexpr std::uintptr_t CameraSkyboxChain = 0x62A1470;
inline constexpr std::uintptr_t TransformSetParent = 0x62E1340;
inline constexpr std::uintptr_t TransformGetPosition = 0x62E3960;
inline constexpr std::uintptr_t RendererGetColour = 0x62E3B60;
}
} // namespace rva

} // namespace robrun::offsets
