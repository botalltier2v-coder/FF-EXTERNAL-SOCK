//
// Created by Sagar Shah on 07/5/2021.
// Updated for ESP + Aimbot only
//

#ifndef COSMIC_MAIN_H
#define COSMIC_MAIN_H

#include "obfuscate.h"
#include "Log.h"
#include "Socket.h"
#include "Structs.h"

// ESP Features
bool showName = false;
bool showDistance = false;
bool showHealth = false;
bool showTeamID = false;
bool showBox = false;
bool showRadarLine = false;
bool showSkeleton = false;
bool showWeapon = false;
bool showEnemyCount = false;
bool show360Warning = false;
bool showHeadDots = false;
bool showGrenadeAlert = false;
bool showLootBox = false;
bool showNation = false;
bool showUID = false;

// Aimbot Features
bool AimBot = false;
bool AimPrediction = false;
bool AimIgnoreKnocked = false;
int aimingRange = 200;
int aimlocation = 1;  // 0=Head, 1=Chest, 2=Pelvis
int aimtarget = 0;
int aimtrigger = 3;

#endif //COSMIC_MAIN_H
