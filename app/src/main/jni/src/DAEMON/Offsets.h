//
// Created by Sagar Shah on 07/5/2021.
// Updated for Free Fire TH
//

#ifndef COSMIC_OFFSETS_H
#define COSMIC_OFFSETS_H

#include<stdint.h>

namespace Bones {
    constexpr auto Head = 0x3B8;
    constexpr auto Neck = 0x3C0;
    constexpr auto Hip = 0x3BC;
    constexpr auto RightShoulder = 0x3F0;
    constexpr auto LeftShoulder = 0x3EC;
    constexpr auto LeftHand = 0x3E4;
    constexpr auto RightHand = 0x3B4;
    constexpr auto LeftAnkle = 0x3D4;
    constexpr auto RightAnkle = 0x3D8;
    constexpr auto Hand = 0x3B4;
    constexpr auto Root = 0x3CC;
    constexpr auto LeftFoot = 0x3DC;
    constexpr auto RightFoot = 0x3E0;
    constexpr auto RootBone = 0x3D0;
    constexpr auto Groin = 0x3C8;
    constexpr auto RightElbow = 0x3FC;
    constexpr auto LeftElbow = 0x400;
    constexpr auto RightWrist = 0x3F4;
    constexpr auto LeftWrist = 0x3F8;
}

namespace Offsets {
    // Il2Cpp Dictionary
    constexpr auto Il2CppDictionaryDataPtr = 0x14;
    constexpr auto Il2CppDictionaryCount = 0x18;
    
    // Match
    constexpr auto CurrentMatch = 0x50;
    constexpr auto MatchStatus = 0x3C;
    
    // Player
    constexpr auto LocalPlayer = 0x44;
    constexpr auto DictionaryEntities = 0x68;
    constexpr auto XPose = 0x78;
    constexpr auto Player_Name = 0x24C;
    constexpr auto IsClientBot = 0x254;
    constexpr auto ShadowState = 0x149C;
    constexpr auto Player_Data = 0x44;
    constexpr auto Player_IsDead = 0x4C;
    
    // Avatar
    constexpr auto AvatarManager = 0x420;
    constexpr auto Avatar = 0x94;
    constexpr auto Avatar_Data = 0x10;
    constexpr auto Avatar_IsVisible = 0x7C;
    constexpr auto Avatar_Data_IsTeam = 0x51;
    
    // Camera
    constexpr auto FollowCamera = 0x3B0;
    constexpr auto Camera = 0x14;
    constexpr auto AimRotation = 0x368;
    constexpr auto MainCameraTransform = 0x1BC;
    constexpr auto AimRotationCheck = 0x378;
    
    // Weapon
    constexpr auto Weapon = 0x35C;
    constexpr auto WeaponRecoil = 0xC;
    constexpr auto WeaponData = 0x44;
    constexpr auto isfiring = 0x48C;
    
    // Misc
    constexpr auto LevelUp = 0x14A8;
    constexpr auto LocalPlayerAttributes = 0x41C;
    constexpr auto HeadCollider = 0x404;
    constexpr auto No_Reload = 0x89;
    
    // InitBase
    constexpr auto InitBase = 0x983FF10;
}

#endif //COSMIC_OFFSETS_H
