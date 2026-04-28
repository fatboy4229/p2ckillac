#pragma once


class TerrainMeta {
public:

    Vector3 GetPosition();

    Vector3 GetSize();
    Vector3 GetOneOverSize();
    static TerrainMeta* GetTerrainMeta();

    static std::string GetGridFromPosTest(Vector3 pos);
};