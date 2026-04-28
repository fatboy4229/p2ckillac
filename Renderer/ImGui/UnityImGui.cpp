#include "pch.h"
#include "fonts.h"

void* UnsafeUtility::PinGCObjectAndGetAddress(void* object, uintptr_t* gcHandle)
{
	static auto addr = (reinterpret_cast<void(*)(void*, uintptr_t*)>(detail::resolve_icall(_("Unity.Collections.LowLevel.Unsafe.UnsafeUtility::PinSystemObjectAndGetAddress"))));
	if (!Memory::IsValidCheck(addr))
		return {};
	static auto func_info = detail::g_uwd_caller->generate(addr);

	return detail::g_uwd_caller->call<void*>(&func_info, object, gcHandle);
}

Shader* Shader::Find(UnityString* name)
{
	ILCall(Shader*, Shader * (*)(UnityString*), "Shader", "Find", 1, "UnityEngine", name);
}

int Shader::PropertyToID(UnityString* name)
{
	ILCall(int, int (*)(UnityString*), "Shader", "PropertyToID", 1, "UnityEngine", name);
}

int Shader::GetPropertyType(int propertyIndex)
{
	ILCall(int, int(*)(void*, int), "Shader", "GetPropertyType", 1, "UnityEngine", this, propertyIndex);
}

UnityString* Shader::GetPropertyName(int index)
{
	ILCall(UnityString*, UnityString*(*)(void*, int), "Shader", "GetPropertyName", 1, "UnityEngine", this, index);
}

bool Shader::HasProperty(UnityString* str)
{
	using FunctionPointer = bool (*)(void*, UnityString*);
	static auto functionPointer = reinterpret_cast<FunctionPointer>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Shader"), _("HasProperty"), 1, _("name"), _("UnityEngine"), 0)));

	// Generate function information using the function pointer.
	static auto func_info = detail::g_uwd_caller->generate(functionPointer);
	//Log("\n hooked");

	auto aaaaa = detail::g_uwd_caller->call<int>(&func_info, this, str);

	unsigned char result = (unsigned char)(aaaaa & 0xFF);

	return result;
}

int Shader::GetPropertyCount()
{
	ILCall(int, int (*)(void*), "Shader", "GetPropertyCount", 0, "UnityEngine", this);
}

void Texture::SetWidth(int width)
{
	ILCall(void, void (*)(void*, int), "Texture", "set_width", 1, "UnityEngine", this, width);
}

void Texture::SetHeight(int height)
{
	ILCall(void, void (*)(void*, int), "Texture", "set_height", 1, "UnityEngine", this, height);
}


int Texture::GetWidth()
{
	ILCall(int, int (*)(void*), "Texture", "get_width", 0, "UnityEngine", this);
}

int Texture::GetHeight()
{
	ILCall(int, int (*)(void*), "Texture", "get_height", 0, "UnityEngine", this);
}

void Texture::set_filterMode(int mode)
{
	ILCall(void, void (*)(void*, int), "Texture", "set_filterMode", 1, "UnityEngine", this, mode);
}

void Texture2D::ctor3(int a1, int a2, uintptr_t a3, bool a4, bool a5)
{

	using LocalP = void(*)(void*, int, int, uintptr_t, bool, bool);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Texture2D"), _(".ctor"), 5, _("mipChain"), _("UnityEngine"), 4)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, a1, a2, a3, a4, a5);
}

Material* Material::New()
{
	uintptr_t klass = il2cpp::FindClass(_("Material"), _("UnityEngine"));

	return (Material*)detail::object_new(klass);
}


void Material::ctor(Shader* shader)
{
	ILCall(void, void (*)(void*, Shader*), "Material", ".ctor", 1, "UnityEngine", this, shader);
}


Shader* Material::get_Shader()
{
	if (!Memory::IsValidCheck(this))
		return nullptr;

	ILCall(Shader*, Shader * (*)(void*), "Material", "get_shader", 0, "UnityEngine", this);
}


Texture* Material::GetTexture(UnityString* name)
{
	if (!Memory::IsValidCheck(this))
		return nullptr;

	ILCall(Texture*, Texture * (*)(void*, UnityString*), "Material", "GetTexture", 1, "UnityEngine", this, name);
}

void Material::SetInt(UnityString* name, int lol)
{
	if (!Memory::IsValidCheck(this))
		return;
	using LocalP = void(*)(void*, UnityString*, int);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Material"), _("SetInt"), 2, _(""), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;
	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, name, lol);
}
void Material::set_Shader(Shader* shader)
{
	if (!Memory::IsValidCheck(this))
		return;

	ILCall(void, void(*)(void*, Shader*), "Material", "set_shader", 1, "UnityEngine", this, shader);
}

void Renderer_::set_reflectionProbeUsage(int type)
{
	if (!Memory::IsValidCheck(this))
		return;

	ILCall(void, void(*)(void*, int), "Renderer", "set_reflectionProbeUsage", 1, "UnityEngine", this, type);
}

void Renderer_::set_material(Material* mat) {

	if (!Memory::IsValidCheck(this))
		return;

	ILCall(void, void(*)(void*, Material*), "Renderer", "SetMaterial", 1, "UnityEngine", this, mat);
}

Material* Renderer_::get_material() {

	if (!Memory::IsValidCheck(this))
		return nullptr;

	ILCall(Material*, Material*(*)(void*), "Renderer", "GetMaterial", 0, "UnityEngine", this);

}


void Material::SetColor(UnityString* name, CColor clr)
{
	if (!Memory::IsValidCheck(this))
		return;

	using LocalP = void(*)(void* UnityString, CColor);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Material"), _("SetColor"), 2, _(""), _("UnityEngine"))));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, name, &clr);
}

void Texture2D::ctor(int a1, int a2, int a3, bool a4, bool a5)
{
	using LocalP = void(*)(void* UnityString, CColor);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Texture2D"), _(".ctor"), 5, _("mipChain"), _("UnityEngine"), 4)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	//static auto addr = *reinterpret_cast<void(**)(void*, int, int, int, bool, bool)>(Il2Cpp::FindMethod(_("Texture2D"), _(".ctor"), 5, _("mipChain"), _("UnityEngine"), 4));
	//if (!Memory::IsValidCheck(addr))
	//	return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, a1, a2, a3, a4, a5);
}

void Texture2D::SetPixels(Array<CColor>* clr)
{
	using LocalP = void (*)(void*, Array<CColor>*);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Texture2D"), _("SetPixels"), 1, _("colors"), _("UnityEngine"), 0)));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return;

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<void>(&func_info, this, clr);
}

Array<CColor>* Texture2D::GetPixels()
{
	using LocalP = Array<CColor>* (*)(void*);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Texture2D"), _("GetPixels"), 0, _(""), _("UnityEngine"))));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<Array<CColor>*>(&func_info, this);
}

void Texture2D::ctor2(int a1, int a2)
{
	using LocalP = void (*)(void*, int, int);
	LocalP ServerRPC_String_Bool = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod2(_("Texture2D"), _(".ctor"), 2, _("Int32"), _("Int32"), nullptr, _("UnityEngine"))));
	if (!Memory::IsValidCheck(ServerRPC_String_Bool))
		return;

	static auto func_info = detail::g_uwd_caller->generate(ServerRPC_String_Bool);

	return detail::g_uwd_caller->call<void>(&func_info, this, a1, a2);
}

Texture2D* Texture2D::New2(int width, int height)
{
	uintptr_t Texture2DClass = 0;
	if (!Texture2DClass)
	{
		Texture2DClass = (uintptr_t)il2cpp::FindClass(XS("Texture2D"), XS("UnityEngine"));
	}
	Texture2D* texture2D = reinterpret_cast<Texture2D*>(detail::object_new(Texture2DClass));

	texture2D->ctor2(width, height);
	return texture2D;
}

Texture2D* Texture2D::New()
{
	uintptr_t klass = il2cpp::FindClass(_("Material"), _("UnityEngine"));

	return (Texture2D*)detail::object_new(klass);
}


void MaterialPropertyBlock::ctor()
{
	ILCall(void, void (*)(void*), "MaterialPropertyBlock", ".ctor", 0, "UnityEngine", this);
}

MaterialPropertyBlock* MaterialPropertyBlock::New()
{
	auto klass = il2cpp::FindClass(_("MaterialPropertyBlock"), _("UnityEngine"));

	return (MaterialPropertyBlock*)detail::object_new(klass);
}

CommandBuffer* CommandBuffer::New()
{
	auto klass = il2cpp::FindClass(_("CommandBuffer"), _("UnityEngine.Rendering"));

	return (CommandBuffer*)detail::object_new(klass);
}

void MaterialPropertyBlock::SetTexture(uint32_t a1, Texture* tex)
{
	using LocalP = uintptr_t(*)(Vector3, Vector3, float, int, int);
	LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("MaterialPropertyBlock"), _("SetTexture"), 2, _("nameID"), _("UnityEngine"), 1)));
	if (!Memory::IsValidCheck(localPlayerFunc))
		return;

	static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);

	return detail::g_uwd_caller->call<void>(&func_info, this, a1, tex);
}

void CommandBuffer::Clear()
{
	ILCall(void, void (*)(void*), "CommandBuffer", "Clear", 0, "UnityEngine.Rendering", this);
}

void CommandBuffer::ctor()
{
	ILCall(void, void (*)(void*), "CommandBuffer", ".ctor", 0, "UnityEngine.Rendering", this);
}

void CommandBuffer::SetName(UnityString* name)
{
	ILCall(void, void (*)(void*, UnityString*), "CommandBuffer", "set_name", 1, "UnityEngine.Rendering", this, name);
}


void CommandBuffer::SetViewport(Rect* a1)
{
	ILCall(void, void (*)(void*, Rect*), "CommandBuffer", "SetViewport", 1, "UnityEngine.Rendering", this, a1);
}

void CommandBuffer::SetViewProjectionMatrices(Matrix4x4* a1, Matrix4x4* a2)
{
	ILCall(void, void (*)(void*, Matrix4x4*, Matrix4x4*), "CommandBuffer", "SetViewProjectionMatrices", 2, "UnityEngine.Rendering", this, a1, a2);
}


void Mesh::ctor()
{
	ILCall(void, void (*)(void*), "Mesh", ".ctor", 0, "UnityEngine", this);
}

void Mesh::MarkDynamic()
{
	ILCall(void, void (*)(void*), "Mesh", "MarkDynamic", 0, "UnityEngine", this);
}

void Mesh::Clear(bool va)
{
	ILCall(void, void (*)(void*, bool), "Mesh", "Clear", 1, "UnityEngine", this, va);
}

void Mesh::set_subMeshCount(int aa)
{
	ILCall(void, void (*)(void*, int), "Mesh", "set_subMeshCount", 1, "UnityEngine", this, aa);
}

void Mesh::UploadMeshData(bool aa)
{
	ILCall(void, void (*)(void*, bool), "Mesh", "UploadMeshData", 1, "UnityEngine", this, aa);
}


void InitializeRenderResources()
{
	_shader = (Shader*)Core::MenuBundle->LoadAsset(UnityString::New(_("Assets/AssetBundleData/guish.shader")), _("Shader"), _("UnityEngine")); // LoadAsset(_("DearImGui-Mesh"), shaderType);

	static uintptr_t shaderGCHandle = 0;
	_shader = (Shader*)UnsafeUtility::PinGCObjectAndGetAddress(_shader, &shaderGCHandle);

	_material = Material::New();
	_material->ctor(_shader);

	_material = (Material*)Object::Instantiate((Object*)_material);

	static uintptr_t materialGCHandle = 0;
	_material = (Material*)UnsafeUtility::PinGCObjectAndGetAddress(_material, &materialGCHandle);

	//!! _material->setHideFlags(HideFlags::HideAndDontSave & ~HideFlags::DontUnloadUnusedAsset);
	_mesh = Mesh::New();
	_mesh->ctor();

	_mesh = (Mesh*)Object::Instantiate((Object*)_mesh);

	static uintptr_t meshGCHandle = 0;
	_mesh = (Mesh*)UnsafeUtility::PinGCObjectAndGetAddress(_mesh, &meshGCHandle);

	_mesh->MarkDynamic();

	TextureManager::Initialize(ImGui::GetIO());
	//TextureManager::BuildFontAtlas(ImGui::GetIO());
}

void DontDestroyOnLoad(Object* object)
{
	// UnityEngine.Object::DontDestroyOnLoad
	ILCall(void, void (*)(Object*), "Object", "DontDestroyOnLoad", 1, "UnityEngine", object);
}

static void AddCommandBuffer(Camera* cam, int eventt, CommandBuffer* buffer)
{
	ILCall(void, void (*)(Camera*, int, CommandBuffer*), "Camera", "AddCommandBuffer", 2, "UnityEngine", cam, eventt, buffer);
}

void UnityImGui::AdjustRenderSize(float width, float height)
{
	_renderTexture->Release();
	_renderTexture->SetWidth((int)width);
	_renderTexture->SetHeight((int)height);
	_renderTexture->Create();

	_rectTransform->SetSizeDelta(Vector2{ width, height });
}


bool UnityImGui::InitImGuiUnity(Camera* camera)
{
	if (!Memory::IsValidCheck(camera))
		return false;

	auto& io = ImGui::GetIO();

	io.BackendRendererName = _("UI");
	io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;

	io.BackendFlags |= ImGuiBackendFlags_HasMouseCursors;
	io.BackendFlags |= ImGuiBackendFlags_HasSetMousePos;
	io.ClipboardUserData = nullptr;

	io.IniFilename = NULL;

	VertexAttributeDescriptor attr = {
	(VertexAttribute::Position),     // attribute_k__BackingField
	(VertexAttributeFormat::Float32), // format_k__BackingField
	2,                                // dimension_k__BackingField
	0                                 // stream_k__BackingField
	};

	_vertexAttributes.emplace_back(attr);


	attr.attribute_k__BackingField = VertexAttribute::TexCoord0;
	attr.format_k__BackingField = VertexAttributeFormat::Float32;
	attr.dimension_k__BackingField = 2;
	attr.stream_k__BackingField = 0;

	_vertexAttributes.emplace_back(attr);

	attr.attribute_k__BackingField = VertexAttribute::TexCoord1;
	attr.format_k__BackingField = VertexAttributeFormat::UInt32;
	attr.dimension_k__BackingField = 1;
	attr.stream_k__BackingField = 0;

	_vertexAttributes.emplace_back(attr);

	_textureID = Shader::PropertyToID(UnityString::New(_("_Texture")));

	_materialProperties = MaterialPropertyBlock::New();

	_materialProperties->ctor();


	static uintptr_t materialPropertiesGCHandle = 0;
	_materialProperties = (MaterialPropertyBlock*)UnsafeUtility::PinGCObjectAndGetAddress(
		_materialProperties, &materialPropertiesGCHandle);


	auto type_o = FromClass(_("Shader"), _("UnityEngine"));

	_commandBuffer = CommandBuffer::New();
	_commandBuffer->ctor();

	static uintptr_t commandBufferGCHandle = 0;
	_commandBuffer = (CommandBuffer*)UnsafeUtility::PinGCObjectAndGetAddress(_commandBuffer, &commandBufferGCHandle);

	_commandBuffer->SetName(UnityString::New(_("System.GUI")));

	InitializeRenderResources();

	prevRect = camera->GetPixelRect();

	auto gameobject_type = FromClass(_("GameObject"), _("UnityEngine"));
	auto renderTexture_type = FromClass(_("RenderTexture"), _("UnityEngine"));

	auto gmo = Core::MenuBundle->LoadAsset_2<GameObject>(_("Assets/AssetBundleData/SystemUI.prefab"), gameobject_type);

	_renderTexture =
		Core::MenuBundle->LoadAsset_2<RenderTexture>(_("Assets/AssetBundleData/RenderTexture.renderTexture"), renderTexture_type);

	auto instance = Object::Instantiate((Object*)gmo);
	DontDestroyOnLoad(instance);

	auto rawImage = GameObject().Find(UnityString::New(_("RawImageUI")));

	_rectTransform = (RectTransform*)GameObject::GetGameObjectComponent2((uintptr_t)rawImage, _("RectTransform"), _("UnityEngine"));

	auto uiCamObj = GameObject().Find(UnityString::New(_("CameraUI")));

	_cameraUI = (Camera*)GameObject::GetGameObjectComponent2((uintptr_t)uiCamObj, _("Camera"), _("UnityEngine"));

	AddCommandBuffer(_cameraUI, 20, _commandBuffer);

	AdjustRenderSize(prevRect.wid, prevRect.hei);

	return true;
}

static void ImGui_ImplWin32_AddKeyEvent(ImGuiIO& io, ImGuiKey key, bool down, int native_keycode, int native_scancode = -1)
{
	io.AddKeyEvent(key, down);
	io.SetKeyEventNativeData(key, native_keycode, native_scancode); // To support legacy indexing (<1.87 user code)
	IM_UNUSED(native_scancode);
}

ImGuiKey KeyCodeToImGuiKey(KeyCode key)
{
	switch (key)
	{
	case KeyCode::tab: return ImGuiKey_Tab;
	case KeyCode::leftarrow: return ImGuiKey_LeftArrow;
	case KeyCode::rightarrow: return ImGuiKey_RightArrow;
	case KeyCode::uparrow: return ImGuiKey_UpArrow;
	case KeyCode::downarrow: return ImGuiKey_DownArrow;
	case KeyCode::pageup: return ImGuiKey_PageUp;
	case KeyCode::pagedown: return ImGuiKey_PageDown;
	case KeyCode::home: return ImGuiKey_Home;
	case KeyCode::end: return ImGuiKey_End;
	case KeyCode::insert: return ImGuiKey_Insert;
	case KeyCode::Delete: return ImGuiKey_Delete;
	case KeyCode::backspace: return ImGuiKey_Backspace;
	case KeyCode::space: return ImGuiKey_Space;
	case KeyCode::Return: return ImGuiKey_Enter;
	case KeyCode::escape: return ImGuiKey_Escape;
	case KeyCode::quote: return ImGuiKey_Apostrophe;
	case KeyCode::comma: return ImGuiKey_Comma;
	case KeyCode::minus: return ImGuiKey_Minus;
	case KeyCode::period: return ImGuiKey_Period;
	case KeyCode::slash: return ImGuiKey_Slash;
	case KeyCode::semicolon: return ImGuiKey_Semicolon;
	case KeyCode::equals: return ImGuiKey_Equal;
	case KeyCode::leftbracket: return ImGuiKey_LeftBracket;
	case KeyCode::backslash: return ImGuiKey_Backslash;
	case KeyCode::rightbracket: return ImGuiKey_RightBracket;
	case KeyCode::backquote: return ImGuiKey_GraveAccent;
	case KeyCode::capslock: return ImGuiKey_CapsLock;
	case KeyCode::scrolllock: return ImGuiKey_ScrollLock;
	case KeyCode::numlock: return ImGuiKey_NumLock;
	case KeyCode::print: return ImGuiKey_PrintScreen;
	case KeyCode::Break: return ImGuiKey_Pause;

	case KeyCode::keypad0: return ImGuiKey_Keypad0;
	case KeyCode::keypad1: return ImGuiKey_Keypad1;
	case KeyCode::keypad2: return ImGuiKey_Keypad2;
	case KeyCode::keypad3: return ImGuiKey_Keypad3;
	case KeyCode::keypad4: return ImGuiKey_Keypad4;
	case KeyCode::keypad5: return ImGuiKey_Keypad5;
	case KeyCode::keypad6: return ImGuiKey_Keypad6;
	case KeyCode::keypad7: return ImGuiKey_Keypad7;
	case KeyCode::keypad8: return ImGuiKey_Keypad8;
	case KeyCode::keypad9: return ImGuiKey_Keypad9;
	case KeyCode::keypadperiod: return ImGuiKey_KeypadDecimal;
	case KeyCode::keypaddivide: return ImGuiKey_KeypadDivide;
	case KeyCode::keypadmultiply: return ImGuiKey_KeypadMultiply;
	case KeyCode::keypadminus: return ImGuiKey_KeypadSubtract;
	case KeyCode::keypadplus: return ImGuiKey_KeypadAdd;
	case KeyCode::keypadenter: return ImGuiKey_KeypadEnter;

	case KeyCode::leftshift: return ImGuiKey_LeftShift;
	case KeyCode::rightshift: return ImGuiKey_RightShift;
	case KeyCode::leftcontrol: return ImGuiKey_LeftCtrl;
	case KeyCode::rightcontrol: return ImGuiKey_RightCtrl;
	case KeyCode::leftalt: return ImGuiKey_LeftAlt;
	case KeyCode::rightalt: return ImGuiKey_RightAlt;

	case KeyCode::zero: return ImGuiKey_0;
	case KeyCode::one: return ImGuiKey_1;
	case KeyCode::two: return ImGuiKey_2;
	case KeyCode::three: return ImGuiKey_3;
	case KeyCode::four: return ImGuiKey_4;
	case KeyCode::five: return ImGuiKey_5;
	case KeyCode::six: return ImGuiKey_6;
	case KeyCode::seven: return ImGuiKey_7;
	case KeyCode::eight: return ImGuiKey_8;
	case KeyCode::nine: return ImGuiKey_9;

	case KeyCode::a: return ImGuiKey_A;
	case KeyCode::b: return ImGuiKey_B;
	case KeyCode::c: return ImGuiKey_C;
	case KeyCode::d: return ImGuiKey_D;
	case KeyCode::e: return ImGuiKey_E;
	case KeyCode::f: return ImGuiKey_F;
	case KeyCode::g: return ImGuiKey_G;
	case KeyCode::h: return ImGuiKey_H;
	case KeyCode::i: return ImGuiKey_I;
	case KeyCode::j: return ImGuiKey_J;
	case KeyCode::k: return ImGuiKey_K;
	case KeyCode::l: return ImGuiKey_L;
	case KeyCode::m: return ImGuiKey_M;
	case KeyCode::n: return ImGuiKey_N;
	case KeyCode::o: return ImGuiKey_O;
	case KeyCode::p: return ImGuiKey_P;
	case KeyCode::q: return ImGuiKey_Q;
	case KeyCode::r: return ImGuiKey_R;
	case KeyCode::s: return ImGuiKey_S;
	case KeyCode::t: return ImGuiKey_T;
	case KeyCode::u: return ImGuiKey_U;
	case KeyCode::v: return ImGuiKey_V;
	case KeyCode::w: return ImGuiKey_W;
	case KeyCode::x: return ImGuiKey_X;
	case KeyCode::y: return ImGuiKey_Y;
	case KeyCode::z: return ImGuiKey_Z;

	case KeyCode::f1: return ImGuiKey_F1;
	case KeyCode::f2: return ImGuiKey_F2;
	case KeyCode::f3: return ImGuiKey_F3;
	case KeyCode::f4: return ImGuiKey_F4;
	case KeyCode::f5: return ImGuiKey_F5;
	case KeyCode::f6: return ImGuiKey_F6;
	case KeyCode::f7: return ImGuiKey_F7;
	case KeyCode::f8: return ImGuiKey_F8;
	case KeyCode::f9: return ImGuiKey_F9;
	case KeyCode::f10: return ImGuiKey_F10;
	case KeyCode::f11: return ImGuiKey_F11;
	case KeyCode::f12: return ImGuiKey_F12;

	default: return ImGuiKey_None;
	}
}

void UnityImGui::ImGui_NewFrame(ImGuiIO& io)
{
	if (!Memory::IsValidCheck(_cameraUI))
		return;
	// prepare frame

	io.DeltaTime = Time::GetUnscaledDeltaTime();

	auto rect = _cameraUI->GetPixelRect();
	io.DisplaySize = ImVec2{ rect.wid, rect.hei };

	auto mousePos = Input().GetMousePosition();

	io.MousePos = ScreenToImgui2({ mousePos.x, mousePos.y });

	//auto mouseWheel = CInput().GetMouseScrollDelta();
	float scroll = Input().GetAxis(UnityString::New(_("Mouse ScrollWheel")));

	io.AddMouseWheelEvent(0.f, scroll);

	io.MouseDown[0] = Input::GetMouseButton(0);
	io.MouseDown[1] = Input::GetMouseButton(1);
	io.MouseDown[2] = Input::GetMouseButton(2);
	//Log("\n Mouse 0: %d", io.MouseDown[0]);

	for (int i{ 0 }; i < KeyCode::mouse6; i++) {
		const auto& is_key_down = Input::GetKeyDown(i);
		const auto& is_key_up = !Input::GetKeyDown(i);

		if (!is_key_down && !is_key_up)
		{
			//printf("\n nigger");
			continue;
		}

		io.AddKeyEvent(ImGuiMod_Ctrl, Input::GetKeyDown(leftcontrol));
		io.AddKeyEvent(ImGuiMod_Shift, Input::GetKeyDown(leftshift));
		io.AddKeyEvent(ImGuiMod_Alt, Input::GetKeyDown(menu));
		io.AddKeyEvent(ImGuiMod_Super, Input::GetKeyDown(KeyCode::leftwindows) || Input::GetKeyDown(KeyCode::rightwindows));

		const ImGuiKey key = KeyCodeToImGuiKey((KeyCode)i);
		if (key != ImGuiKey_None)
			ImGui_ImplWin32_AddKeyEvent(io, key, is_key_down, i);
	}

	if (Input::GetAnyKey())
	{
		const auto& input_string = Input::GetInputString();
		if (!Memory::IsValidCheck(input_string))
			return;

		if (!Memory::IsValidCheck(input_string->m_buffer))
			return;

		io.AddInputCharacterUTF16(*input_string->m_buffer);
	}
}
void* FindObjectsByTypeInternal(uintptr_t* type, FindObjectsInactive findObjectsInactive,
	FindObjectsSortMode sortMode)
{
	static auto addr = (reinterpret_cast<void(*)(CSubMeshDescriptor*, uint32_t, int)>(detail::resolve_icall(_("UnityEngine.Object::FindObjectsByType"))));
	if (!Memory::IsValidCheck(addr))
		return {};



	static auto func_info = detail::g_uwd_caller->generate(addr);

	return  detail::g_uwd_caller->call<void*>(&func_info, type, &findObjectsInactive, &sortMode);
}

template <typename T>
static Array<T>* FindObjectsByType(uintptr_t* type, FindObjectsInactive findObjectsInactive,
	FindObjectsSortMode sortMode)
{
	return (Array<T>*)FindObjectsByTypeInternal(type, findObjectsInactive, sortMode);
}

struct CPostProcessLayer
{
};

void FixPostprocessingUnityBug()
{
	auto postProcessLayer_type = FromClass(_("PostProcessLayer"), _("UnityEngine.Rendering.PostProcessing"));

	auto layers = FindObjectsByType< CPostProcessLayer*>(
		postProcessLayer_type, FindObjectsInactive::Include, FindObjectsSortMode::None);

	for (size_t i = 0; i < layers->GetSize(); i++)
	{
		auto layer = layers->Get(i);

		Memory::write<bool>((uintptr_t)layer + 0xB5, false);
	}
}

static const Matrix4x4 identityMatrix = {
	{1.f, 0.f, 0.f, 0.f},
	{0.f, 1.f, 0.f, 0.f},
	{0.f, 0.f, 1.f, 0.f},
	{0.f, 0.f, 0.f, 1.f},
};

Matrix4x4 Ortho(float left, float right, float bottom, float top, float zNear, float zFar)
{
	using LocalP = uintptr_t(*)(Vector3, Vector3, float, int, int);
	static LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("Matrix4x4"), _("Ortho"), 6, _(""), _("UnityEngine"))));
	if (!Memory::IsValidCheck(addr))
		return {};

	static auto func_info = detail::g_uwd_caller->generate(addr);

	Matrix4x4 data;
	detail::g_uwd_caller->call<void>(&func_info, &data, left, right, bottom, top, zNear, zFar);
	return data;
	//ILCall(Matrix4x4, "Matrix4x4", "Ortho", "UnityEngine", "float,float,float,float,float,float", left, right, bottom, top, zNear, zFar);
}


void CreateDrawCommands(CommandBuffer* commandBuffer, ImDrawData* draw_data, Vector2 fbSize)
{
	uintptr_t prevTextureId = 0;
	vec4_t   clipOffset =
		vec4_t(draw_data->DisplayPos.x, draw_data->DisplayPos.y, draw_data->DisplayPos.x, draw_data->DisplayPos.y);

	vec4_t clipScale = vec4_t(draw_data->FramebufferScale.x, draw_data->FramebufferScale.y,
		draw_data->FramebufferScale.x, draw_data->FramebufferScale.y);

	auto rect = Rect{ 0.f, 0.f, fbSize.x, fbSize.y };
	commandBuffer->SetViewport(&rect);

	auto mTran = Matrix4x4::Translate(Vector3(0.5f / fbSize.x, 0.5f / fbSize.y, 0.f));


	auto mOrtho = Ortho(0.f, fbSize.x, fbSize.y, 0.f, 0.f, 1.f);
	// Small adjustment to improve text.

	commandBuffer->SetViewProjectionMatrices(&mTran, &mOrtho);

	int subOf = 0;
	for (int n = 0, nMax = draw_data->CmdListsCount; n < nMax; ++n)
	{
		auto drawList = draw_data->CmdLists[n];

		for (int i = 0, iMax = drawList->CmdBuffer.Size; i < iMax; ++i, ++subOf)
		{
			auto drawCmd = drawList->CmdBuffer[i];

			// Project scissor rectangle into framebuffer space and skip if fully outside.

			vec4_t clipSize =
				vec4_t{ drawCmd.ClipRect.x, drawCmd.ClipRect.y, drawCmd.ClipRect.z, drawCmd.ClipRect.w } - clipOffset;
			vec4_t clip = vec4_t::Scale(clipSize, clipScale);

			if (clip.x >= fbSize.x || clip.y >= fbSize.y || clip.z < 0.f || clip.w < 0.f)
				continue;

			// set shader property for texture
			_materialProperties->SetTexture(_textureID, (Texture*)drawCmd.TextureId);

			auto clipRect = Rect{ clip.x, fbSize.y - clip.w, clip.z - clip.x, clip.w - clip.y };

			commandBuffer->EnableScissorRect(&clipRect); // Invert y.
			commandBuffer->DrawMesh(_mesh, (Matrix4x4*)&identityMatrix, _material, subOf, -1, _materialProperties);
		}
	}
	commandBuffer->DisableScissorRect();
}

void UpdateMesh(ImDrawData* draw_data)
{
	int subMeshCount = 0;

	for (int n = 0, nMax = draw_data->CmdListsCount; n < nMax; ++n)
	{
		subMeshCount += draw_data->CmdLists[n]->CmdBuffer.Size;
	}

	if (_prevSubMeshCount != subMeshCount)
	{
		// Occasionally crashes when changing subMeshCount without clearing first.
		_mesh->Clear(true);
		_mesh->set_subMeshCount(_prevSubMeshCount = subMeshCount);
	}
	//_mesh->Clear(true);
	//_mesh->set_subMeshCount(subMeshCount);
	//_prevSubMeshCount = subMeshCount;

	_mesh->SetVertexBufferParams(draw_data->TotalVtxCount, _vertexAttributes);
	_mesh->SetIndexBufferParams(draw_data->TotalIdxCount, IndexFormat::UInt16);

	//  Upload data into mesh.
	int vtxOf = 0;
	int idxOf = 0;

	std::vector<CSubMeshDescriptor> descriptors{};

	for (int n = 0, nMax = draw_data->CmdListsCount; n < nMax; ++n)
	{
		auto drawList = draw_data->CmdLists[n];

		_mesh->SetVertexBufferData(
			0, drawList->VtxBuffer.Data, 0, vtxOf, drawList->VtxBuffer.Size, sizeof(ImDrawVert), NoMeshChecks);


		_mesh->SetIndexBufferData(
			drawList->IdxBuffer.Data, 0, idxOf, drawList->IdxBuffer.Size, sizeof(ImDrawIdx), NoMeshChecks);

		// Define subMeshes.
		for (int i = 0, iMax = drawList->CmdBuffer.Size; i < iMax; ++i)
		{
			auto cmd = drawList->CmdBuffer[i];


			CSubMeshDescriptor descriptor{
				.bounds = Boundss{Vector3{0, 0, 0}, Vector3{0,0,0}},
				.topology = MeshTopology::Triangles,
				.indexStart = idxOf + (int)cmd.IdxOffset,
				.indexCount = (int)cmd.ElemCount,
				.baseVertex = vtxOf + (int)cmd.VtxOffset,
			};

			descriptors.emplace_back(descriptor);
		}

		vtxOf += drawList->VtxBuffer.Size;
		idxOf += drawList->IdxBuffer.Size;
	}

	_mesh->SetSubMeshes(descriptors.data(), descriptors.size(), NoMeshChecks);
	_mesh->UploadMeshData(false);
}

void UnityImGui::RenderCustomDrawData(ImDrawData* draw_data, Camera* mainCam)
{
	if (!Memory::IsValidCheck(mainCam))
		return;

	_commandBuffer->Clear();

	auto cached = Memory::read<uintptr_t>(_mesh + 0x10);

	if (cached == 0)
	{
		// cigan ukradl renderer
		// delay nez se znova nahodi kvuli bramboram
		static float timer = 0.f;

		if (timer > 3.f)
		{
			InitializeRenderResources();
			FixPostprocessingUnityBug();

			timer = 0.f;
		}
		else
		{
			timer += Time::GetDeltaTime();
		}

		return;
	}

	auto rect = mainCam->GetPixelRect();

	if (rect.wid != prevRect.wid || rect.hei != prevRect.hei)
	{
		AdjustRenderSize(rect.wid, rect.hei);
		prevRect = rect;
	}


	auto    scall = (draw_data->DisplaySize * draw_data->FramebufferScale);
	Vector2 fbOSize(scall.x, scall.y);

	// Avoid rendering when minimized.
	if (fbOSize.x <= 0.f || fbOSize.y <= 0.f || draw_data->TotalVtxCount == 0)
		return;

	UpdateMesh(draw_data);

	CreateDrawCommands(_commandBuffer, draw_data, fbOSize);
}

ImVec4 HexToColorVec4(unsigned int hex_color, float alpha)
{
	ImVec4 color;

	color.x = ((hex_color >> 16) & 0xFF) / 255.0f;
	color.y = ((hex_color >> 8) & 0xFF) / 255.0f;
	color.z = (hex_color & 0xFF) / 255.0f;
	color.w = alpha;

	return color;
}

void UnityImGui::SetupFonts()
{
	ImGui::StyleColorsDark( );

	ImFontConfig font_cfg{ };

	font_cfg.FontDataOwnedByAtlas = false;
	font_cfg.PixelSnapH = true;

	static ImVector<ImWchar> ranges;
	ImFontGlyphRangesBuilder builder;

	static const ImWchar rrr[] = {
		0x0020,
		0x00FF,
		0x0100,
		0x024F,
		0,
	};

	builder.AddRanges(rrr);
	builder.AddRanges( ImGui::GetIO( ).Fonts->GetGlyphRangesJapanese());              
	builder.AddRanges( ImGui::GetIO( ).Fonts->GetGlyphRangesCyrillic());                
	builder.AddRanges( ImGui::GetIO( ).Fonts->GetGlyphRangesChineseSimplifiedCommon()); 	
	builder.BuildRanges(&ranges);

	defaultFont =  ImGui::GetIO().Fonts->AddFontFromMemoryTTF(tahoma_font, sizeof(tahoma_font), 12.f, &font_cfg, ranges.Data);
	fonts::esp = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(lana_pixel_font, sizeof(lana_pixel_font), 13.f, &font_cfg, ranges.Data);

	ImGui::GetIO( ).Fonts->Build( );

	ImFontConfig cfg;
	cfg.FontDataOwnedByAtlas = false;

	auto& io = ImGui::GetIO( );

	font = io.Fonts->AddFontFromMemoryTTF( fontbinary, sizeof( fontbinary ), 16, &cfg );
	fontb = io.Fonts->AddFontFromMemoryTTF( fontboldbinary, sizeof( fontboldbinary ), 16, &cfg );
	const static ImWchar icons_ranges[ ] = { 0x1 + 1000, 0x1 + 5881, 0 };
	icons = io.Fonts->AddFontFromMemoryTTF( iconsbinary, sizeof( iconsbinary ), 16, &cfg, icons_ranges );
	icons12 = io.Fonts->AddFontFromMemoryTTF( iconsbinary, sizeof( iconsbinary ), 12, &cfg, icons_ranges );
	icons14 = io.Fonts->AddFontFromMemoryTTF( iconsbinary, sizeof( iconsbinary ), 14, &cfg, icons_ranges );
}

void Renderer::RenderTextOutline(ImVec2 pos, ImColor color, ImColor outlineColor, const char* text)
{
	outlineColor.Value.w = color.Value.w;

	auto g = ImGui::GetBackgroundDrawList();
	auto font = ImGui::GetFont();

	float offset = 1.f;

	/*using namespace SettingsData;
	if (settings->visuals.general.BiggerESPFont)
	{
		offset = 1.2f;
	}*/

	auto fntSize = ImGui::GetFont()->FontSize;

	const auto shadow = CColor::black(color.Value.w);

	//	ImGui::GetBackgroundDrawList()->AddText(pos + ImVec2(1.f, 1.f), ImColor(shadow.r, shadow.g, shadow.b, shadow.a), text);
	//	ImGui::GetBackgroundDrawList()->AddText(pos, color, text);

		// g->AddText(font, fntSize + 2.f, ImVec2(pos.x - 1.f, pos.y - 1.f), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x - offset, pos.y), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x + offset, pos.y), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x, pos.y - offset), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x, pos.y + offset), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x - offset, pos.y + offset), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x + offset, pos.y - offset), outlineColor, text);

	g->AddText(font, fntSize, ImVec2(pos.x - offset, pos.y - offset), outlineColor, text);
	g->AddText(font, fntSize, ImVec2(pos.x + offset, pos.y + offset), outlineColor, text);

	g->AddText(font, fntSize, pos, color, text);
}