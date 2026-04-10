//
// Free Fire ESP Daemon - ESP + Aimbot
//

#include "main.h"
#include "Utilities.h"
#include "socket.h"

using namespace std;

// ESP/Aimbot settings
bool isAimBot = false;
float aimRadius = 200;
int aimlocation = 1;  // 0=Head, 1=Chest, 2=Pelvis
int aimtarget = 0;
int aimtrigger = 3;
bool aimprediction = false;
bool aimignoreknocked = false;

// Debug flag - set to true to enable address logging
static bool debugMode = true;
static int debugCounter = 0;

void UpdateCoordinator(Response &response);
void DebugAddresses();

int main(int argc, char *argv[]) {
    LOGI("[FFESP] Daemon starting...");
    
    if (!Create()) {
        LOGE("[FFESP] Socket can't create");
        return -1;
    }
    if (!Connect()) {
        LOGE("[FFESP] Socket can't connect");
        return -1;
    }
    LOGI("[FFESP] Socket connected");
    
    Request request{};
    receive((void *)&request);
    
    if (request.Mode == InitMode) {
        Width = request.ScreenWidth;
        Height = request.ScreenHeight;
        
        LOGI("[FFESP] Looking for Free Fire process...");
        target_pid = find_pid("com.dts.freefireth");
        
        if (target_pid <= 0) {
            LOGE("[FFESP] Game not running! PID: %d", target_pid);
            return -1;
        }
        LOGI("[FFESP] Found game PID: %d", target_pid);
        
        if (Height > Width) {
            swap(Height, Width);
        }
        
        LOGI("[FFESP] Screen: %dx%d", Width, Height);
        
        if (!getModule()) {
            LOGE("[FFESP] Can't find libil2cpp.so base address");
            return -1;
        }
        LOGI("[FFESP] libil2cpp.so base: 0x%lX", (unsigned long)libbase);
        
        // Debug addresses on startup
        if (debugMode) {
            DebugAddresses();
        }
    }
    
    LOGI("[FFESP] Starting main loop...");
    
    while ((receive((void *)&request) > 0)) {
        Response response{};
        response.Success = true;
        response.PlayerCount = 0;
        response.ItemsCount = 0;
        response.VehicleCount = 0;
        response.GrenadeCount = 0;
        response.LootBoxCount = 0;
        
        // Update Aimbot settings from request
        aimRadius = (float)request.aimbot.aimingRange;
        aimlocation = request.aimbot.aimlocation;
        aimtarget = request.aimbot.aimtarget;
        aimtrigger = request.aimbot.aimtrigger;
        aimprediction = request.aimbot.aimprediction;
        aimignoreknocked = request.aimbot.aimignoreknocked;
        isAimBot = request.memory.AimBot;
        
        UpdateCoordinator(response);
        
        send((void *)&response, sizeof(response));
    }
    
    LOGI("[FFESP] Daemon closing...");
    Close();
    return 0;
}

// Debug function to log all addresses being found
void DebugAddresses() {
    LOGI("[FFESP] ========== DEBUG ADDRESSES ==========");
    
    // InitBase
    uintptr_t initBaseAddr = getRealOffset(Offsets::InitBase);
    uintptr_t initBase = getMemoryAddr(initBaseAddr);
    LOGI("[FFESP] InitBase Offset: 0x%X", Offsets::InitBase);
    LOGI("[FFESP] InitBase Address: 0x%lX", (unsigned long)initBaseAddr);
    LOGI("[FFESP] InitBase Value: 0x%lX", (unsigned long)initBase);
    
    if (initBase == 0) {
        LOGE("[FFESP] InitBase is NULL - offsets may be wrong!");
        return;
    }
    
    // CurrentMatch
    uintptr_t currentMatchAddr = initBase + Offsets::CurrentMatch;
    uintptr_t currentMatch = getMemoryAddr(currentMatchAddr);
    LOGI("[FFESP] CurrentMatch Offset: 0x%X", Offsets::CurrentMatch);
    LOGI("[FFESP] CurrentMatch Address: 0x%lX", (unsigned long)currentMatchAddr);
    LOGI("[FFESP] CurrentMatch Value: 0x%lX", (unsigned long)currentMatch);
    
    if (currentMatch == 0) {
        LOGI("[FFESP] CurrentMatch is NULL - not in match yet");
        return;
    }
    
    // MatchStatus
    int matchStatus = Read<int>(currentMatch + Offsets::MatchStatus);
    LOGI("[FFESP] MatchStatus Offset: 0x%X", Offsets::MatchStatus);
    LOGI("[FFESP] MatchStatus Value: %d", matchStatus);
    
    // LocalPlayer
    uintptr_t localPlayerAddr = currentMatch + Offsets::LocalPlayer;
    uintptr_t localPlayer = getMemoryAddr(localPlayerAddr);
    LOGI("[FFESP] LocalPlayer Offset: 0x%X", Offsets::LocalPlayer);
    LOGI("[FFESP] LocalPlayer Address: 0x%lX", (unsigned long)localPlayerAddr);
    LOGI("[FFESP] LocalPlayer Value: 0x%lX", (unsigned long)localPlayer);
    
    // DictionaryEntities
    uintptr_t entitiesDictAddr = currentMatch + Offsets::DictionaryEntities;
    uintptr_t entitiesDict = getMemoryAddr(entitiesDictAddr);
    LOGI("[FFESP] DictionaryEntities Offset: 0x%X", Offsets::DictionaryEntities);
    LOGI("[FFESP] DictionaryEntities Address: 0x%lX", (unsigned long)entitiesDictAddr);
    LOGI("[FFESP] DictionaryEntities Value: 0x%lX", (unsigned long)entitiesDict);
    
    if (entitiesDict != 0) {
        int entityCount = GetDictionaryCount(entitiesDict);
        LOGI("[FFESP] Entity Count: %d", entityCount);
    }
    
    // Camera
    if (localPlayer != 0) {
        uintptr_t followCameraAddr = localPlayer + Offsets::FollowCamera;
        uintptr_t followCamera = getMemoryAddr(followCameraAddr);
        LOGI("[FFESP] FollowCamera Offset: 0x%X", Offsets::FollowCamera);
        LOGI("[FFESP] FollowCamera Value: 0x%lX", (unsigned long)followCamera);
        
        if (followCamera != 0) {
            uintptr_t camera = getMemoryAddr(followCamera + Offsets::Camera);
            LOGI("[FFESP] Camera Offset: 0x%X", Offsets::Camera);
            LOGI("[FFESP] Camera Value: 0x%lX", (unsigned long)camera);
        }
    }
    
    LOGI("[FFESP] ========================================");
}

void UpdateCoordinator(Response &response) {
    // Debug every 60 frames (approximately 1 second at 60fps)
    bool shouldDebug = debugMode && (++debugCounter % 60 == 0);
    
    // Get InitBase pointer
    uintptr_t initBase = getMemoryAddr(getRealOffset(Offsets::InitBase));
    if (initBase == 0) {
        if (shouldDebug) LOGI("[FFESP] InitBase is NULL");
        return;
    }
    
    // Get CurrentMatch
    uintptr_t currentMatch = getMemoryAddr(initBase + Offsets::CurrentMatch);
    if (currentMatch == 0) {
        if (shouldDebug) LOGI("[FFESP] CurrentMatch is NULL");
        return;
    }
    
    // Check match status
    int matchStatus = Read<int>(currentMatch + Offsets::MatchStatus);
    if (matchStatus == 0) {
        if (shouldDebug) LOGI("[FFESP] Not in match (status=0)");
        return; // Not in match
    }
    
    // Get local player
    uintptr_t localPlayer = getMemoryAddr(currentMatch + Offsets::LocalPlayer);
    if (localPlayer == 0) {
        if (shouldDebug) LOGI("[FFESP] LocalPlayer is NULL");
        return;
    }
    
    // Get entities dictionary
    uintptr_t entitiesDict = getMemoryAddr(currentMatch + Offsets::DictionaryEntities);
    if (entitiesDict == 0) {
        if (shouldDebug) LOGI("[FFESP] EntitiesDict is NULL");
        return;
    }
    
    int entityCount = GetDictionaryCount(entitiesDict);
    if (entityCount <= 0 || entityCount > 100) {
        if (shouldDebug) LOGI("[FFESP] Invalid entity count: %d", entityCount);
        return;
    }
    
    uintptr_t entityData = GetDictionaryData(entitiesDict);
    if (entityData == 0) {
        if (shouldDebug) LOGI("[FFESP] EntityData is NULL");
        return;
    }
    
    if (shouldDebug) {
        LOGI("[FFESP] === Frame Debug ===");
        LOGI("[FFESP] InitBase: 0x%lX", (unsigned long)initBase);
        LOGI("[FFESP] CurrentMatch: 0x%lX", (unsigned long)currentMatch);
        LOGI("[FFESP] LocalPlayer: 0x%lX", (unsigned long)localPlayer);
        LOGI("[FFESP] EntityCount: %d", entityCount);
    }
    
    // Get camera info
    uintptr_t followCamera = getMemoryAddr(localPlayer + Offsets::FollowCamera);
    MinimalViewInfo camView{};
    camView.FOV = 90.0f; // Default FOV
    
    if (followCamera != 0) {
        uintptr_t camera = getMemoryAddr(followCamera + Offsets::Camera);
        if (camera != 0) {
            uintptr_t mainCamTransform = getMemoryAddr(camera + Offsets::MainCameraTransform);
            if (mainCamTransform != 0) {
                camView.Location = Read<Vector3>(mainCamTransform);
                camView.Rotation = Read<FRotator>(camera + Offsets::AimRotation);
                
                if (shouldDebug) {
                    LOGI("[FFESP] Camera Pos: %.1f, %.1f, %.1f", 
                         camView.Location.X, camView.Location.Y, camView.Location.Z);
                    LOGI("[FFESP] Camera Rot: %.1f, %.1f, %.1f", 
                         camView.Rotation.Pitch, camView.Rotation.Yaw, camView.Rotation.Roll);
                }
            }
        }
    }
    
    // Variables for aimbot
    float closestDistance = 99999.0f;
    Vector3 aimTarget = {0, 0, 0};
    
    // Iterate through entities
    int playersFound = 0;
    for (int i = 0; i < entityCount && response.PlayerCount < maxplayerCount; i++) {
        uintptr_t entity = getMemoryAddr(entityData + i * sizeof(uintptr_t));
        if (entity == 0) continue;
        
        // Skip local player
        if (entity == localPlayer) continue;
        
        // Get player data
        uintptr_t playerData = getMemoryAddr(entity + Offsets::Player_Data);
        if (playerData == 0) continue;
        
        // Check if dead
        if (IsPlayerDead(playerData)) continue;
        
        // Get avatar manager
        uintptr_t avatarMgr = getMemoryAddr(entity + Offsets::AvatarManager);
        if (avatarMgr == 0) continue;
        
        // Get avatar
        uintptr_t avatar = getMemoryAddr(avatarMgr + Offsets::Avatar);
        if (avatar == 0) continue;
        
        // Get avatar data
        uintptr_t avatarData = getMemoryAddr(avatar + Offsets::Avatar_Data);
        if (avatarData == 0) continue;
        
        // Skip teammates
        if (IsSameTeam(avatarData)) continue;
        
        // Get position from XPose
        uintptr_t xpose = getMemoryAddr(entity + Offsets::XPose);
        if (xpose == 0) continue;
        
        Vector3 position = Read<Vector3>(xpose);
        
        // Calculate distance
        float distance = Vector3::Distance(position, camView.Location) / 100.0f;
        if (distance < 0 || distance > 500) continue;
        
        // World to screen
        Vector3 screenPos = WorldToScreen(position, camView, Width, Height);
        if (screenPos.Z <= 0) continue;
        
        playersFound++;
        
        // Fill player data
        PlayerData *data = &response.Players[response.PlayerCount];
        
        GetPlayerName(playerData, data->Name, sizeof(data->Name));
        data->TeamID = 0;
        data->Health = 100.0f;
        data->HealthMax = 100.0f;
        data->Distance = distance;
        data->IsRobot = IsPlayerBot(playerData);
        data->HeadLocation = screenPos;
        data->RootLocation = screenPos;
        data->HeadLocation.Y -= 50; // Offset head above root
        
        // Get bones using Free Fire offsets
        Vector3 headPos = GetBoneLocation(entity, Bones::Head);
        Vector3 neckPos = GetBoneLocation(entity, Bones::Neck);
        Vector3 chestPos = GetBoneLocation(entity, Bones::Hip);
        Vector3 pelvisPos = GetBoneLocation(entity, Bones::Groin);
        
        // Convert bones to screen
        Vector3 headScreen = WorldToScreen(headPos, camView, Width, Height);
        Vector3 neckScreen = WorldToScreen(neckPos, camView, Width, Height);
        Vector3 chestScreen = WorldToScreen(chestPos, camView, Width, Height);
        Vector3 pelvisScreen = WorldToScreen(pelvisPos, camView, Width, Height);
        
        if (headScreen.Z > 0) {
            data->HeadLocation = headScreen;
        }
        
        data->Bone.neck = neckScreen;
        data->Bone.chest = chestScreen;
        data->Bone.pelvis = pelvisScreen;
        data->Bone.lShoulder = WorldToScreen(GetBoneLocation(entity, Bones::LeftShoulder), camView, Width, Height);
        data->Bone.rShoulder = WorldToScreen(GetBoneLocation(entity, Bones::RightShoulder), camView, Width, Height);
        data->Bone.lElbow = WorldToScreen(GetBoneLocation(entity, Bones::LeftElbow), camView, Width, Height);
        data->Bone.rElbow = WorldToScreen(GetBoneLocation(entity, Bones::RightElbow), camView, Width, Height);
        data->Bone.lWrist = WorldToScreen(GetBoneLocation(entity, Bones::LeftWrist), camView, Width, Height);
        data->Bone.rWrist = WorldToScreen(GetBoneLocation(entity, Bones::RightWrist), camView, Width, Height);
        data->Bone.lAnkle = WorldToScreen(GetBoneLocation(entity, Bones::LeftAnkle), camView, Width, Height);
        data->Bone.rAnkle = WorldToScreen(GetBoneLocation(entity, Bones::RightAnkle), camView, Width, Height);
        
        // Aimbot target selection
        if (isAimBot) {
            Vector3 targetPos;
            Vector3 targetScreen;
            
            // Select aim location based on setting
            switch (aimlocation) {
                case 0: // Head
                    targetPos = headPos;
                    targetScreen = headScreen;
                    break;
                case 1: // Chest
                    targetPos = chestPos;
                    targetScreen = chestScreen;
                    break;
                case 2: // Pelvis
                    targetPos = pelvisPos;
                    targetScreen = pelvisScreen;
                    break;
                default:
                    targetPos = headPos;
                    targetScreen = headScreen;
                    break;
            }
            
            // Calculate distance from crosshair
            float screenCenterX = Width / 2.0f;
            float screenCenterY = Height / 2.0f;
            float distFromCenter = sqrtf(
                powf(targetScreen.X - screenCenterX, 2) + 
                powf(targetScreen.Y - screenCenterY, 2)
            );
            
            // Check if within aim radius and closer than current target
            if (distFromCenter < aimRadius && distFromCenter < closestDistance) {
                closestDistance = distFromCenter;
                aimTarget = targetScreen;
            }
        }
        
        response.PlayerCount++;
        
        // Debug first player found
        if (shouldDebug && playersFound == 1) {
            LOGI("[FFESP] Player[0]: %s", data->Name);
            LOGI("[FFESP] Player[0] Pos: %.1f, %.1f, %.1f", position.X, position.Y, position.Z);
            LOGI("[FFESP] Player[0] Screen: %.1f, %.1f", screenPos.X, screenPos.Y);
            LOGI("[FFESP] Player[0] Distance: %.1fm", distance);
        }
    }
    
    if (shouldDebug) {
        LOGI("[FFESP] Players found: %d", response.PlayerCount);
        if (isAimBot && closestDistance < 99999.0f) {
            LOGI("[FFESP] Aimbot target at: %.1f, %.1f (dist: %.1f)", 
                 aimTarget.X, aimTarget.Y, closestDistance);
        }
    }
}
