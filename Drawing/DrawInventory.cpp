#include "pch.h"

void DrawInventory::Draw()
{
    static ImVec2 pos = ImVec2(50.0f, 50.0f);
    static bool dragging = false;
    static ImVec2 dragOffset = ImVec2(0, 0);

    if (!Core::IsConnected)
        return;

    if (!Settings::Players::PlayerInventory)
        return;

    if (!Core::HotbarTarget.IsValid())
        return;

    auto inventory = Core::HotbarTarget.TargetPlayer->GetInventory();
    if (!Memory::IsValidCheck(inventory))
        return;

    auto belt = Memory::read<uintptr_t>(inventory + Offsets::PlayerInventory::ContainerBelt);
    if (!Memory::IsValidCheck(belt))
        return;

    uintptr_t itemList2 = Memory::read<uintptr_t>(belt + Offsets::ItemContainer::ItemList);
    if (!Memory::IsValidCheck(itemList2))
        return;

    auto itemList = UnityList(itemList2);
    auto drawList = ImGui::GetBackgroundDrawList();

    float width = 150.0f;
    float height = 20.0f + (itemList.GetCount() * 18.0f);

    ImVec2 mouse = ImGui::GetMousePos();
    bool hovered = (mouse.x >= pos.x && mouse.x <= pos.x + width &&
        mouse.y >= pos.y && mouse.y <= pos.y + height);

    // --- Dragging ---
    if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        dragging = true;
        dragOffset = ImVec2(mouse.x - pos.x, mouse.y - pos.y);
    }
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
        dragging = false;

    if (dragging)
        pos = ImVec2(mouse.x - dragOffset.x, mouse.y - dragOffset.y);

    // --- Background ---
    drawList->AddRectFilled(
        pos,
        ImVec2(pos.x + width, pos.y + height),
        IM_COL32(25, 25, 25, 180),
        5.0f
    );

    // --- Player name ---
    std::string playerName = to_ansi(Core::HotbarTarget.TargetPlayer->get_displayName()->m_buffer);
    ImVec2 nameSize = ImGui::CalcTextSize(playerName.c_str());
    float textX = pos.x + (width - nameSize.x) * 0.5f;
    drawList->AddText(ImVec2(textX, pos.y + 2.0f), IM_COL32(255, 255, 255, 255), playerName.c_str());

    // --- Separator ---
    ImU32 colorStart = IM_COL32(255, 0, 0, 255);
    ImU32 colorEnd = IM_COL32(201, 0, 84, 255);
    float lineY = pos.y + 15.0f;
    drawList->AddRectFilledMultiColor(
        ImVec2(pos.x + 5, lineY),
        ImVec2(pos.x + width - 5, lineY + 1.0f),
        colorStart, colorEnd, colorEnd, colorStart
    );

    // --- Items ---
    float itemY = lineY + 6.0f;
    const float iconSize = 14.0f; // small icon size

    for (int i = 0; i < itemList.GetCount(); ++i)
    {
        auto item = (PlayerItem*)itemList.Get(i);
        if (!Memory::IsValidCheck(item))
            continue;

        ItemDefinition* def = Memory::read<ItemDefinition*>((uintptr_t)item + Offsets::Item::definition);
        if (!Memory::IsValidCheck(def))
            continue;

        int amount = Memory::read<int>((uintptr_t)item + Offsets::Item::Amount);
        std::string itemName = def->GetDisplayName()->read_string();
        if (itemName.empty())
            continue;

        // Get icon sprite
        auto sprite = item->GetIconSprite();
        if (Memory::IsValidCheck(sprite))
        {
            auto texture = sprite->GetTexture();
            if (Memory::IsValidCheck(texture))
            {
                ImVec2 iconPos(pos.x + 6.0f, itemY - 1.0f);
                drawList->AddImage(
                    texture,
                    iconPos,
                    ImVec2(iconPos.x + iconSize, iconPos.y + iconSize),
                    ImVec2(0, 0),
                    ImVec2(1, 1),
                    IM_COL32(255, 255, 255, 255)
                );
            }
        }

        // Draw text
        char buf[64];
        sprintf_s(buf, _("%s x%d"), itemName.c_str(), amount);

        ImVec2 textSize = ImGui::CalcTextSize(buf);
        float itemX = pos.x + iconSize + 10.0f; // offset text after icon
        drawList->AddText(ImVec2(itemX, itemY + 1.0f), IM_COL32(220, 220, 220, 255), buf);

        itemY += 16.0f;
    }
}