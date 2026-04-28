#pragma once
inline std::vector<uint8_t> MenuAssetBundle;
inline std::vector<uint8_t> AetherIconBundle;
inline std::vector<uint8_t> FluentChamBundle;
inline std::vector<uint8_t> espfont{};
inline std::vector<uint8_t> icoin{};
inline std::vector<uint8_t> icons2{};
inline std::vector<uint8_t> verdana_font{};
inline std::vector<uint8_t> aether_icon_b{};
inline std::vector<uint8_t> aether_icon_a{};
inline std::vector<uint8_t> pixel_font2{};

inline ISteamClient* m_pSteamClient = nullptr;
inline HSteamUser    pHSteamUser = 0;
inline HSteamPipe    pHSteamPipe = 0;
inline ISteamHTTP* m_pSteamHTTP = nullptr;
inline ISteamUtils* steamUtils{};
inline HSteamUser SteamAPI_GetHSteamUser()
{
	return 0;
};

namespace Base64
{
	bool IsBase64(uint8_t c);
	void Decode(const char* encodedStr, int in_len, std::vector<uint8_t>& out);
	std::string Encode(const std::vector<uint8_t>& data);
} // namespace Base64

class AssetBundle;

class AssetDownloader {
public:
	AssetDownloader();
	~AssetDownloader();
public:
	bool GetBundle(std::vector<uint8_t>& bndlOut, uint64_t hashName);
	bool GetFont(std::vector<uint8_t>& fntOut, uint64_t hashedName);
	bool GetAssetBundle(std::vector<uint8_t>& BundleOutBytes, AssetBundle*& bundleOut, uint64_t hashedName, float delay);
	bool SetupAllBundles();
	void ClearAllCachedMemory();
	void SendRequest(
		std::string& outJson,
		std::string hashName
	);
	void SendRequest3(
		std::vector<uint8_t>& outJson,
		int seed, int size
	);
private:
	std::unordered_map<uint64_t, bool> loadedFonts;
	std::unordered_map<uint64_t, bool> loadedBundles;

	// Wrapper that handles caching internally
	bool LoadFontIfNeeded(std::vector<uint8_t>& fontBuffer, uint64_t hashedName);
	bool LoadBundleIfNeeded(std::vector<uint8_t>& bundleBytes, AssetBundle*& bundleOut, uint64_t hashedName, float delay);

};
class Shader;

class AssetBundle {
public:
	AssetBundle* LoadFromMemory(unsigned char* Buffer, int arraySize);
	Shader* LoadAsset(UnityString* str, const char* klass, const char* namespacez);
	void Unload(bool all);
	template<typename T = uintptr_t>
	T* LoadAsset_2(const char* name, void* type) {


		static auto addr = (reinterpret_cast<T * (*)(void*, UnityString*, void*)>(detail::resolve_icall(_("UnityEngine.AssetBundle::LoadAsset_Internal"))));
		if (!Memory::IsValidCheck(addr))
			return {};

		static auto func_info = detail::g_uwd_caller->generate(addr);

		return detail::g_uwd_caller->call<T*>(&func_info, this, UnityString::New(name), type);
	}
	AssetBundle* LoadFromFile(UnityString* path, unsigned int crc, unsigned int offset);
};