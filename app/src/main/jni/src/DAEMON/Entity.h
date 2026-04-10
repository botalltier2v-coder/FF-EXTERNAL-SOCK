//
// Created for Free Fire ESP
//

#ifndef COSMIC_ENTITY_H
#define COSMIC_ENTITY_H

// Free Fire Game Structures
struct FFMatch {
    uintptr_t ptr;
    int status;
};

struct FFPlayer {
    uintptr_t ptr;
    char name[64];
    int teamId;
    float health;
    bool isDead;
    bool isBot;
    Vector3 position;
};

struct FFCamera {
    uintptr_t ptr;
    Vector3 position;
    FRotator rotation;
    float fov;
};

// Helper to read Il2Cpp Dictionary
int GetDictionaryCount(uintptr_t dict) {
    if (dict == 0) return 0;
    return Read<int>(dict + Offsets::Il2CppDictionaryCount);
}

uintptr_t GetDictionaryData(uintptr_t dict) {
    if (dict == 0) return 0;
    return getMemoryAddr(dict + Offsets::Il2CppDictionaryDataPtr);
}

// Get player name from Free Fire
void GetPlayerName(uintptr_t playerData, char* outName, int maxLen) {
    if (playerData == 0) {
        strcpy(outName, "Unknown");
        return;
    }
    
    uintptr_t namePtr = getMemoryAddr(playerData + Offsets::Player_Name);
    if (namePtr == 0) {
        strcpy(outName, "Unknown");
        return;
    }
    
    // Il2Cpp String: length at offset 0x10, chars at offset 0x14
    int len = Read<int>(namePtr + 0x10);
    if (len <= 0 || len > maxLen - 1) {
        strcpy(outName, "Unknown");
        return;
    }
    
    // Read UTF-16 string and convert to ASCII
    for (int i = 0; i < len && i < maxLen - 1; i++) {
        uint16_t ch = Read<uint16_t>(namePtr + 0x14 + i * 2);
        outName[i] = (ch < 128) ? (char)ch : '?';
    }
    outName[len] = '\0';
}

// Check if player is dead
bool IsPlayerDead(uintptr_t playerData) {
    if (playerData == 0) return true;
    return Read<bool>(playerData + Offsets::Player_IsDead);
}

// Check if player is bot
bool IsPlayerBot(uintptr_t playerData) {
    if (playerData == 0) return false;
    return Read<bool>(playerData + Offsets::IsClientBot);
}

// Get player health
float GetPlayerHealth(uintptr_t avatar) {
    if (avatar == 0) return 0;
    // Health is typically in avatar data
    return 100.0f; // Placeholder - needs proper offset
}

// Check if player is visible
bool IsPlayerVisible(uintptr_t avatar) {
    if (avatar == 0) return false;
    uintptr_t avatarData = getMemoryAddr(avatar + Offsets::Avatar_Data);
    if (avatarData == 0) return false;
    return Read<bool>(avatarData + Offsets::Avatar_IsVisible);
}

// Check if same team
bool IsSameTeam(uintptr_t avatarData) {
    if (avatarData == 0) return false;
    return Read<bool>(avatarData + Offsets::Avatar_Data_IsTeam);
}

// Get bone location from entity using bone offset
Vector3 GetBoneLocation(uintptr_t entity, uintptr_t boneOffset) {
    Vector3 result = {0, 0, 0};
    
    if (entity == 0) return result;
    
    // Try to get bone position from avatar manager
    uintptr_t avatarMgr = getMemoryAddr(entity + Offsets::AvatarManager);
    if (avatarMgr == 0) return result;
    
    // Read bone position from the bone offset
    uintptr_t bonePtr = getMemoryAddr(avatarMgr + boneOffset);
    if (bonePtr != 0) {
        result = Read<Vector3>(bonePtr);
    } else {
        // Fallback: try reading directly from entity + bone offset
        result = Read<Vector3>(entity + boneOffset);
    }
    
    return result;
}

#endif //COSMIC_ENTITY_H
