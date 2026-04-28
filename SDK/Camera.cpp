#include "pch.h"

Camera* Camera::GetMain()
{
    ILCall(Camera*, Camera * (*)(), "Camera", "get_main", 0, "UnityEngine", );
}

float Camera::get_fov()
{
    ILCall(float, float(*)(void*), "Camera", "get_fieldOfView", 0, "UnityEngine", this);
}
float Camera::get_aspect()
{
    ILCall(float, float(*)(void*), "Camera", "get_aspect", 0, "UnityEngine", this);
}

void Camera::set_aspect(float value)
{
    ILCall(void, void(*)(void*, float), "Camera", "set_aspect", 1, "UnityEngine", this, value);
}

Rect Camera::GetPixelRect()
{
    //ILCall(Rect, "Camera", "get_pixelRect", "UnityEngine", "", this);
    using LOS = Rect(*)(Camera*);
    static  LOS addr = reinterpret_cast<LOS>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Camera"), _("get_pixelRect"), _("UnityEngine"), 0)));
    if (!Memory::IsValidCheck(addr))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(addr);
    Rect data;
    detail::g_uwd_caller->call<void>(&func_info, &data, this);
    return data;
}

Vector3 Camera::WorldToScreenPoint(Vector3 point)
{
    if (!Memory::IsValidCheck(this))
        return Vector3();

    using LOS = Vector3(*)(Camera*, Vector3);
    static LOS LineOfSightFunc = reinterpret_cast<LOS>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("Camera"), _("WorldToScreenPoint"), _("UnityEngine"), 1)));
    if (!Memory::IsValidCheck(LineOfSightFunc))
        return {};

    static auto func_info = detail::g_uwd_caller->generate(LineOfSightFunc);

    Vector3 data;
    detail::g_uwd_caller->call<void>(&func_info, &data, this, &point);
    return data;
}

bool Camera::WorldToScreenVec2Ex(std::array<Vector3, 8>& positions, std::array<Vector3, 8>& screenPos, Rect& screen)
{
    if (!Memory::IsValidCheck(this))
        return {};

    int        offCount = 0;

    for (int i = 0; i < positions.size(); i++)
    {
        auto       vec = this->WorldToScreenPoint(positions[i]);
        const bool isOff = (vec.z < (0.001f)) || (screen.Contains(vec) == false);

        if (isOff)
            offCount++;
        vec.y = screen.hei - vec.y;
        screenPos[i] = vec;
    }

    if (offCount == 8)
        return false;

    return true;
}


bool Camera::WorldToScreen(Vector3 position, Vector3& screen_point) {
    if (!Memory::IsValidCheck(this))
        return {};

    auto a1 = il2cpp::FindClass(_("MainCamera"), _(""));
    auto a2 = Memory::read<uintptr_t>(a1 + Offsets::MainCamera::Chain1);
    auto a3 = Memory::read<uintptr_t>(a2 + Offsets::MainCamera::Chain2);
    auto a4 = Memory::read<uintptr_t>(a3 + Offsets::MainCamera::Chain3);

    auto matrix = Memory::read<Matrix4x42*>(a4 + 0x30C);
    if (!matrix->m)
        return false;

    __m128 trans_vec = _mm_set_ps(0.0f, matrix->m[2][3], matrix->m[1][3], matrix->m[0][3]);
    __m128 right_vec = _mm_set_ps(0.0f, matrix->m[2][0], matrix->m[1][0], matrix->m[0][0]);
    __m128 up_vec = _mm_set_ps(0.0f, matrix->m[2][1], matrix->m[1][1], matrix->m[0][1]);

    __m128 element_pos = _mm_set_ps(0.0f, position.z, position.y, position.x);

    __m128 dot_trans = _mm_dp_ps(trans_vec, element_pos, 0x71);
    __m128 dot_right = _mm_dp_ps(right_vec, element_pos, 0x71);
    __m128 dot_up = _mm_dp_ps(up_vec, element_pos, 0x71);

    float result_trans[4];
    float result_right[4];
    float result_up[4];

    _mm_store_ps(result_trans, dot_trans);
    _mm_store_ps(result_right, dot_right);
    _mm_store_ps(result_up, dot_up);

    float w = result_trans[0] + matrix->m[3][3];

    if (w < 0.001f)
        return false;

    float x = result_right[0] + matrix->m[3][0];
    float y = result_up[0] + matrix->m[3][1];

    screen_point.x = std::floorf((Screen::GetWidth() / 2) * (1.f + x / w));
    screen_point.y = std::floorf((Screen::GetHeight() / 2) * (1.f - y / w));
    screen_point.z = w; // Assuming you want to store 'w' in the third component of Vector3

    return true;
}

Vector2 Camera::WorldToScreen(Vector3 worldPosition)
{
    auto screenPosition = this->WorldToScreenPoint(worldPosition);
    screenPosition.y = ((float)Screen::GetHeight()) - screenPosition.y;

    if (screenPosition.z < 0.001f)
        return Vector2();

    return Vector2(screenPosition.x, screenPosition.y);
}

bool Camera::WorldToScreen(const Vector3& position, Vector2& screen_point)
{
    if (!Memory::IsValidCheck(this))
        return {};

    //   auto screen = this->GetPixelRect();

    auto vec = this->WorldToScreenPoint(position);

    if (vec.z < (0.001f))
        return false;

    // if (screen.Contains(vec) == false)
     //   return false;

    screen_point = { vec.x, Screen::GetHeight() - vec.y };
    return true;
}

