//
// Created for Free Fire ESP
//

#ifndef COSMIC_STRUCTS_H
#define COSMIC_STRUCTS_H

struct MinimalViewInfo {
    Vector3 Location;
    FRotator Rotation;
    float FOV;
};

struct CameraCacheEntry {
    float TimeStamp;
    char chunks[0xC];
    MinimalViewInfo POV;
};

Vector3 TransformToLocation(FTransform c2w, FTransform transform) {
    return MatrixToVector(MatrixMultiplication(TransformToMatrix(transform), TransformToMatrix(c2w)));
}

void ClampAngles(FRotator &angles) {
    if (angles.Pitch > 180) angles.Pitch -= 360;
    if (angles.Pitch < -180) angles.Pitch += 360;
    if (angles.Pitch < -75.f) angles.Pitch = -75.f;
    else if (angles.Pitch > 75.f) angles.Pitch = 75.f;
    while (angles.Yaw < -180.0f) angles.Yaw += 360.0f;
    while (angles.Yaw > 180.0f) angles.Yaw -= 360.0f;
}

Vector3 WorldToScreen(Vector3 worldLocation, MinimalViewInfo camViewInfo, int screenWidth, int screenHeight) {
    FMatrix tempMatrix = RotatorToMatrix(camViewInfo.Rotation);

    Vector3 vAxisX(tempMatrix.M[0][0], tempMatrix.M[0][1], tempMatrix.M[0][2]);
    Vector3 vAxisY(tempMatrix.M[1][0], tempMatrix.M[1][1], tempMatrix.M[1][2]);
    Vector3 vAxisZ(tempMatrix.M[2][0], tempMatrix.M[2][1], tempMatrix.M[2][2]);

    Vector3 vDelta = worldLocation - camViewInfo.Location;
    Vector3 vTransformed(Vector3::Dot(vDelta, vAxisY), Vector3::Dot(vDelta, vAxisZ), Vector3::Dot(vDelta, vAxisX));

    float fov = camViewInfo.FOV;
    float screenCenterX = (screenWidth / 2.0f);
    float screenCenterY = (screenHeight / 2.0f);

    float X = (screenCenterX + vTransformed.X * (screenCenterX / tanf(fov * (3.14159265358979323846f / 360.0f))) / vTransformed.Z);
    float Y = (screenCenterY - vTransformed.Y * (screenCenterX / tanf(fov * (3.14159265358979323846f / 360.0f))) / vTransformed.Z);
    float Z = vTransformed.Z;

    return {X, Y, Z};
}

#define maxplayerCount 50
#define maxvehicleCount 20
#define maxitemsCount 100
#define maxgrenadeCount 10
#define maxlootBoxCount 25

enum Mode {
    InitMode = 1,
};

struct PlayerWeapon {
    bool IsWeapon = false;
    int WeaponId;
    int CurBulletNumInClip;
};

struct PlayerBone {
    Vector3 neck;
    Vector3 chest;
    Vector3 pelvis;
    Vector3 lShoulder;
    Vector3 rShoulder;
    Vector3 lElbow;
    Vector3 rElbow;
    Vector3 lWrist;
    Vector3 rWrist;
    Vector3 lThigh;
    Vector3 rThigh;
    Vector3 lKnee;
    Vector3 rKnee;
    Vector3 lAnkle;
    Vector3 rAnkle;
};

struct Memory {
    bool AimBot;
    bool BulletTrack;
    bool LessRecoil;
    bool ZeroRecoil;
    bool InstantHit;
    bool FastShootInterval;
    bool HitX;
    bool SmallCrosshair;
    bool NoShake;
};

struct Aimbot {
    int aimingRange;
    int aimlocation;
    int aimtarget;
    int aimtrigger;
    bool aimprediction;
    bool aimignoreknocked;
};

struct PlayerData {
    char Name[34];
    char PlayerNationByte[32];
    char PlayerUID[32];
    int TeamID;
    float Health;
    float HealthMax;
    float Distance;
    bool IsRobot;
    Vector3 HeadLocation;
    Vector3 RootLocation;
    PlayerWeapon EnemyWeapon;
    PlayerBone Bone;
};

struct GrenadeData {
    int Type;
    float Distance;
    Vector3 Location;
};

struct VehicleData {
    char Name[50];
    float Distance;
    Vector3 Location;
};

struct ItemData {
    char Name[50];
    float Distance;
    Vector3 Location;
};

struct LootBox {
    float Distance;
    Vector3 Location;
};

struct Request {
    int Mode;
    int VersionCode;
    int ScreenWidth;
    int ScreenHeight;
    Memory memory;
    Aimbot aimbot;
};

struct Response {
    bool Success;
    int PlayerCount;
    int VehicleCount;
    int ItemsCount;
    int GrenadeCount;
    int LootBoxCount;
    PlayerData Players[maxplayerCount];
    GrenadeData Grenade[maxgrenadeCount];
    VehicleData Vehicles[maxvehicleCount];
    ItemData Items[maxitemsCount];
    LootBox LotBox[maxlootBoxCount];
};

#endif //COSMIC_STRUCTS_H
