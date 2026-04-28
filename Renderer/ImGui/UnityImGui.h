#pragma once



inline uintptr_t* FromClass(const char* name, const char* namespaze)
{
	auto klass = il2cpp::FindClass(name, namespaze);

	if (!klass)
		return nullptr;

	auto type = detail::class_get_type(klass);

	if (!type)
		return nullptr;

	return (uintptr_t*)detail::type_get_object(type);
}

#define IL2CPP_ZERO_LEN_ARRAY 0


template <typename T> struct WeakArray
{
	uint64_t lenght;
	union {
		T         data[IL2CPP_ZERO_LEN_ARRAY];
		uintptr_t ptr;
	};
};

static ImVec2 ScreenToImgui2(Vector2 point)
{
	return { point.x, Screen::GetHeight() - point.y };
}

class UnsafeUtility {
public:
	//Unity.Collections.LowLevel.Unsafe
	static void* PinGCObjectAndGetAddress(void* object, uintptr_t* gcHandle);
};


class Texture : public Object
{
public:
	int GetWidth();
	int GetHeight();
	void SetWidth(int width);
	void SetHeight(int height);

	void set_filterMode(int mode);
};


class Shader
{
public:
	enum ShaderPropertyType // TypeDefIndex: 16988
	{
		// Fields
		Color = 0,
		Vector = 1,
		Float = 2,
		Range = 3,
		Texture = 4,
		Int = 5,
	};

	static Shader* Find(UnityString* name);

	static int PropertyToID(UnityString* name);

	int GetPropertyCount();
	UnityString* GetPropertyName(int index);
	int GetPropertyType(int propertyIndex);
	bool HasProperty(UnityString* str);
};

class Material : public Object {
public:
	void ctor(Shader* shader);
	static Material* New();
	Shader* get_Shader();
	void set_Shader(Shader* shader);
	void SetColor(UnityString* name, CColor clr);
	void SetInt(UnityString* name, int lol);
	Texture* GetTexture(UnityString* name);
};


class Renderer_ {
public:
	Material* get_material();
	void set_material(Material* mat);
	void set_reflectionProbeUsage(int type);
};

class Texture2D : public Texture
{
public:
	void ctor3(int a1, int a2, uintptr_t a3, bool a4, bool a5);
	void ctor(int a1, int a2, int a3, bool a4, bool a5);
	static Texture2D* New2(int width, int height);
	Texture2D* New();
	void ctor2(int a1, int a2);
	void SetPixels(Array<CColor>* clr);
	Array<CColor>* GetPixels();

	bool Resize(int width, int height)
	{
		ILCall(bool, bool(*)(void*, int, int), "Texture2D", "Resize", 2, "UnityEngine", this, width, height);
	}

	void Apply()
	{
		ILCall(void, void(*)(void*), "Texture2D", "Apply", -1, "UnityEngine", this);
	}

	void Apply(bool a1, bool a2)
	{
		ILCall(void, void(*)(void*, bool, bool), "Texture2D", "Apply", 2, "UnityEngine", this, a1, a2);
	}

	uint8_t* GetWritableImageData(int32_t a1)
	{
		ILCall(uint8_t*, uint8_t * (*)(void*, int32_t), "Texture2D", "GetWritableImageData", 1, "UnityEngine", this, a1);
	}

	uint64_t GetRawImageDataSize()
	{
		ILCall(uint64_t, uint64_t(*)(void*), "Texture2D", "GetRawImageDataSize", 0, "UnityEngine", this);
	}

	WeakArray<uint8_t> GetRawTextureData_byte()
	{
		auto arrayLen = GetRawImageDataSize();

		auto writableData = GetWritableImageData(0);

		WeakArray<uint8_t> arr;
		arr.lenght = arrayLen;
		arr.ptr = (uintptr_t)writableData;

		return arr;
		//((CArray<uint8_t> * (__thiscall*)(void*))(addr))(this);
	}
};

class MaterialPropertyBlock
{
public:
	void ctor();
	void SetTexture(uint32_t a1, Texture* tex);


	static MaterialPropertyBlock* New();
};

class Mesh {
public:
	void ctor();
	void MarkDynamic();
	void Clear(bool va);
	void set_subMeshCount(int aa);
	void UploadMeshData(bool aa);
	static Mesh* New()
	{
		auto klass = il2cpp::FindClass(_("Mesh"), _("UnityEngine"));
		return (Mesh*)detail::object_new(klass);
	}


	void SetSubMeshes(CSubMeshDescriptor* desc, uint32_t count, MeshUpdateFlags flags)
	{

		static auto addr = (reinterpret_cast<void(*)(CSubMeshDescriptor*, uint32_t, MeshUpdateFlags)>(detail::resolve_icall(_("UnityEngine.Mesh::SetAllSubMeshesAtOnceFromNativeArray"))));
		if (!Memory::IsValidCheck(addr))
			return;

		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<void>(&func_info, this, desc, 0, count, &flags);

	}

	void SetVertexBufferData(int stream, void* data, int32_t dataStart, int32_t meshBufferStart, int32_t count,
		int32_t elemSize, MeshUpdateFlags flags)
	{
		static auto ActiveSelf = reinterpret_cast<void(*)(void*, int32_t, void*, int32_t, int32_t, int32_t, int32_t, MeshUpdateFlags)>(detail::resolve_icall(_("UnityEngine.Mesh::InternalSetVertexBufferData")));
		static auto func_info = detail::g_uwd_caller->generate(ActiveSelf);
		return
			detail::g_uwd_caller->call<void>(&func_info, this, stream, data, dataStart, meshBufferStart, count, elemSize);
	}

	void SetIndexBufferData(
		void* data, int32_t dataStart, int32_t meshBufferStart, int32_t count, int32_t elemSize, MeshUpdateFlags flags)
	{
		static auto addr = (reinterpret_cast<void(*)(void*, int32_t, int32_t, int32_t, int32_t, MeshUpdateFlags)>(detail::resolve_icall(_("UnityEngine.Mesh::InternalSetIndexBufferData"))));
		if (!Memory::IsValidCheck(addr))
			return;



		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<void>(&func_info, this, data, dataStart, meshBufferStart, count, elemSize, &flags);
	}


	void SetIndexBufferParams(uint32_t indexCount, IndexFormat format)
	{
		static auto addr = (reinterpret_cast<void(*)(Mesh*, uint32_t, IndexFormat)>(detail::resolve_icall(_("UnityEngine.Mesh::SetIndexBufferParams"))));
		if (!Memory::IsValidCheck(addr))
			return;

		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<void>(&func_info, this, indexCount, &format);
	}


	void SetVertexBufferParams(int32_t vertexCount, const std::vector<VertexAttributeDescriptor>& attributes)
	{
		static auto addr = (reinterpret_cast<void(*)(Mesh*, int32_t, const VertexAttributeDescriptor*, int32_t)>(detail::resolve_icall(_("UnityEngine.Mesh::SetVertexBufferParamsFromPtr"))));
		if (!Memory::IsValidCheck(addr))
			return;

		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<void>(&func_info, this, vertexCount, (void*)attributes.data(), attributes.size());
	}
};


class CommandBuffer {
public:
	void ctor();
	void Clear();


	static CommandBuffer* New();


	void SetViewport(Rect* a1);
	void SetViewProjectionMatrices(Matrix4x4* a1, Matrix4x4* a2);
	void SetName(UnityString* name);

	void EnableScissorRect(Rect* rect)
	{
		static auto addr = (reinterpret_cast<void(*)(CommandBuffer*, Rect*)>(detail::resolve_icall(_("UnityEngine.Rendering.CommandBuffer::EnableScissorRect"))));
		if (!Memory::IsValidCheck(addr))
			return;

		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<void>(&func_info, this, rect);
	}

	void DisableScissorRect()
	{
		static auto addr = (reinterpret_cast<void(*)(CommandBuffer*)>(detail::resolve_icall(_("UnityEngine.Rendering.CommandBuffer::DisableScissorRect"))));
		if (!Memory::IsValidCheck(addr))
			return;

		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<void>(&func_info, this);
	}

	void DrawMesh(Mesh* a1, Matrix4x4* a2, Material* a3, uint32_t a4, int32_t a5, MaterialPropertyBlock* a6)
	{
		ILCall(void, void (*)(void*, Mesh*, Matrix4x4*, Material*, uint32_t, int32_t, MaterialPropertyBlock*), "CommandBuffer", "DrawMesh", 6, "UnityEngine.Rendering", this, a1, a2, a3, a4, a5, a6);
	}
};

struct RenderTexture
{
	static void ReleaseTemporary(RenderTexture* rt) {
		using LocalP = uintptr_t(*)(Vector3, Vector3, float, int, int);
		LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("RenderTexture"), _("ReleaseTemporary"), 1, _(""), _("UnityEngine"))));
		//if (!Memory::IsValidCheck(localPlayerFunc))
		//	return false;

		//static auto addr = (*reinterpret_cast<void(__thiscall**)(void*)>(Il2Cpp::FindMethod(_("RenderTexture"), _("ReleaseTemporary"), 1, _(""), _("UnityEngine"))));
		if (!Memory::IsValidCheck(addr))
			return;

		static auto func_info = detail::g_uwd_caller->generate(addr);
		return detail::g_uwd_caller->call<void>(&func_info, rt);
	}


	static void SetActive(RenderTexture* rt)
	{
		ILCall(void, void (*)(RenderTexture*), "RenderTexture", "set_active", 1, "UnityEngine", rt);
	}

	void Release()
	{
		ILCall(void, void (*)(void*), "RenderTexture", "Release", 0, "UnityEngine", this);
	}

	bool Create()
	{
		using LocalP = uintptr_t(*)(Vector3, Vector3, float, int, int);
		LocalP addr = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod(_("RenderTexture"), _("Create"), 0, _(""), _("UnityEngine"))));
		if (!Memory::IsValidCheck(addr))
			return 0;

		static auto func_info = detail::g_uwd_caller->generate(addr);

		detail::g_uwd_caller->call<bool>(&func_info, this);
		//ILCall(bool, bool(*)(void*), "RenderTexture", "Create", "UnityEngine", 0, this);
	}

	void SetWidth(int width)
	{
		ILCall(void, void (*)(void*, int), "RenderTexture", "set_width", 1, "UnityEngine", this, width);
	}

	void SetHeight(int height)
	{
		ILCall(void, void (*)(void*, int), "RenderTexture", "set_height", 1, "UnityEngine", this, height);
	}
};

class RectTransform : public Transform {
public:


	void SetSizeDelta(Vector2 size)
	{
		ILCall(void, void (*)(void*, Vector2), "RectTransform", "set_sizeDelta_Injected", 1, "UnityEngine", this, &size);
	}

	Rect GetRect()
	{
		using LocalP = uintptr_t(*)(void*);
		LocalP localPlayerFunc = reinterpret_cast<LocalP>(Memory::read<uintptr_t>(il2cpp::FindMethod_2(_("RectTransform"), _("get_rect"), _("UnityEngine"))));
		if (!Memory::IsValidCheck(localPlayerFunc))
			return {};

		static auto func_info = detail::g_uwd_caller->generate(localPlayerFunc);
		Rect data;
		detail::g_uwd_caller->call<void>(&func_info, &data, this);
		return data;
	}
};

inline std::vector<uint8_t> tahoma{};

static std::vector<VertexAttributeDescriptor> _vertexAttributes{};
static Material* _material = nullptr;
static Mesh* _mesh = nullptr;
static Shader* _shader = nullptr;
static Camera* _camera = nullptr;
static uint32_t                _textureID = 0;
static MaterialPropertyBlock* _materialProperties = nullptr;
static int                     _prevSubMeshCount = 1;

inline CommandBuffer* _commandBuffer;
inline ImFont* defaultFont;
inline ImFont* categoryFont;
inline ImFont* defaultFont2;

inline ImFont* font;
inline ImFont* fontb;
inline ImFont* icons;
inline ImFont* icons12;
inline ImFont* icons14;

static Texture2D* _atlasTexture = nullptr;

static Rect prevRect = {};
static RectTransform* _rectTransform = nullptr;
static Camera* _cameraUI = nullptr;

static RenderTexture* _renderTexture = nullptr;

namespace TextureManager
{
	inline void Initialize(ImGuiIO const& io)
	{

		auto atlasPtr = io.Fonts;

		unsigned char* out_pixels;
		int            out_width;
		int            out_height;
		int            out_bytes_per_pixel;

		atlasPtr->GetTexDataAsRGBA32(&out_pixels, &out_width, &out_height, &out_bytes_per_pixel);

		WeakArray<uint8_t> srcData = {};
		srcData.lenght = uint64_t(out_width * out_height * out_bytes_per_pixel);
		srcData.ptr = (uintptr_t)out_pixels;

		auto textureKlass = il2cpp::FindClass(_("Texture2D"), _("UnityEngine"));
		_atlasTexture = (Texture2D*)detail::object_new(textureKlass);
		//printf("\n _atlasTexture [before] - %p", _atlasTexture);

		_atlasTexture->ctor(out_width, out_height, 4, false, false);
		//printf("\n _atlasTexture- %p", _atlasTexture);
		static uintptr_t texGCHandle = 0;
		_atlasTexture = (Texture2D*)UnsafeUtility::PinGCObjectAndGetAddress(_atlasTexture, &texGCHandle);

		_atlasTexture->set_filterMode(0);

		auto dstData = _atlasTexture->GetRawTextureData_byte();

		int stride = out_width * out_bytes_per_pixel;
		// flip y
		for (size_t y = 0; y < out_height; y++)
		{
			auto  srcIndex = y * stride;
			void* src = (void*)(srcData.ptr + srcIndex);

			auto  dstIndex = (out_height - y - 1) * stride;
			void* dst = (void*)(dstData.ptr + dstIndex);

			memcpy(dst, src, stride);
		}

		_atlasTexture->Apply(true, false);

		io.Fonts->SetTexID(_atlasTexture);
	}

	inline void BuildFontAtlas(ImGuiIO const& io)
	{
		io.Fonts->AddFontDefault();
		io.Fonts->Flags = ImFontAtlasFlags_NoMouseCursors;
		io.Fonts->Build();
	}

} // namespace TextureManager

namespace fonts
{
	inline ImFont* logo;
	inline ImFont* esp;
	inline ImFont* defaultFont;
	inline ImFont* boldFont;
	inline ImFont* categoryFont;
	inline ImFont* fonts[8] = { };
	inline ImFont* IconsFonts;
	inline ImFont* aetherIcon;
	inline ImFont* PixelFont2;
	inline float defaultFontSize{};
}

class UnityImGui {
public:
	static void SetupFonts();
	static bool InitImGuiUnity(Camera* camera);
	static void AdjustRenderSize(float width, float height);
	static void RenderCustomDrawData(ImDrawData* draw_data, Camera* mainCam);
	static void ImGui_NewFrame(ImGuiIO& io);
	static void Shutdown();
};

class Renderer {
public:
	static void draw_rect(const ImVec2& position, const ImVec2& size, const CColor& color, float rounding = 0.f);
	static void RenderTextOutline(ImVec2 pos, ImColor color, ImColor outlineColor, const char* text);
	static void draw_box(const ImVec2& position, const ImVec2& size, float thickness, const CColor& color, float rounding = 0.f);
	static void draw_box_border(const ImVec2& position, const ImVec2& size, float thickness, const CColor& color,
		const CColor& border = CColor::black(), float rounding = 0.f);
};