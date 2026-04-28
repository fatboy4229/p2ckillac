#include "pch.h"

Vector3 TerrainMeta::GetPosition()
{
    return Memory::read< Vector3>(this + 0x18);
}

Vector3 TerrainMeta::GetSize()
{
    return Memory::read< Vector3>(this + 0x24);
}

Vector3 TerrainMeta::GetOneOverSize()
{
    return Memory::read< Vector3>(this + 0x30);
}

TerrainMeta* TerrainMeta::GetTerrainMeta()
{
    uintptr_t kl = il2cpp::FindClass(_("TerrainMeta"), _(""));
    if (!Memory::IsValidCheck(kl))
        return {};

    TerrainMeta* test = Memory::read<TerrainMeta*>(kl + 0xb8);
    if (!Memory::IsValidCheck(test))
        return {};

    return test;
}

std::string TerrainMeta::GetGridFromPosTest(Vector3 pos)
{
    TerrainMeta* Meta = GetTerrainMeta();

    if (!Memory::IsValidCheck((void*)Meta))
        return _("");

    Vector3 get_Size = Memory::read< Vector3>((uint64_t)Meta + 0x24);

    char letter = 'A';
    auto world_size = get_Size.x;

    int x = std::floor((float)((pos.x + (world_size / 2)) / 146.3f));
    x = x % 26;
    float z = (std::floor(world_size / 146.3f)) - std::floor((pos.z + (world_size / 2)) / 146.3f);
    letter = (char)(letter + x);
    z -= 1;
    if (z < 0)
        return _("");

    return std::string(1, letter) + std::to_string((int)z);
}