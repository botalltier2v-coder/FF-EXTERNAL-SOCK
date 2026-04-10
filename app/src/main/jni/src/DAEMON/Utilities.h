//
// Free Fire Utilities
//

#ifndef COSMIC_UTILITIES_H
#define COSMIC_UTILITIES_H

#include <string>

using namespace std;

bool isContain(string str, string check) {
    size_t found = str.find(check);
    return (found != string::npos);
}

int GetGrenadeType(string classname) {
    if (classname.find("Grenade_Smoke") != std::string::npos) return 1;
    if (classname.find("Grenade_Burn") != std::string::npos) return 2;
    if (classname.find("Grenade_Stun") != std::string::npos) return 3;
    if (classname.find("Grenade_Frag") != std::string::npos) return 4;
    return 0;
}

bool IsItems(const char *classname) {
    if (strstr(classname, "Weapon")) return true;
    if (strstr(classname, "Item")) return true;
    if (strstr(classname, "Pickup")) return true;
    return false;
}

// Simple player weapon struct
PlayerWeapon getPlayerWeapon(uintptr_t address) {
    PlayerWeapon playerWeapon;
    playerWeapon.IsWeapon = false;
    playerWeapon.WeaponId = 0;
    playerWeapon.CurBulletNumInClip = 0;
    
    if (address == 0) return playerWeapon;
    
    uintptr_t weaponPtr = getMemoryAddr(address + Offsets::Weapon);
    if (weaponPtr != 0) {
        playerWeapon.IsWeapon = true;
        uintptr_t weaponData = getMemoryAddr(weaponPtr + Offsets::WeaponData);
        if (weaponData != 0) {
            playerWeapon.WeaponId = Read<int>(weaponData);
        }
    }
    
    return playerWeapon;
}

#endif //COSMIC_UTILITIES_H
