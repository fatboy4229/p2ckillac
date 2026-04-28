#include "pch.h"

AssetBundle* AssetBundle::LoadFromMemory(unsigned char* Buffer, int arraySize)
{
	// return {};
	int halfSize = arraySize / 2;
	int remainingSize = arraySize - halfSize;

	// Create full array initially
	il2cppArray<unsigned char>* arr = (il2cppArray<unsigned char>*)detail::new_array(il2cpp::FindClass(_("Byte"), _("System")), arraySize);

	// Copy first half
	for (size_t i = 0; i < halfSize; i++)
	{
		arr->WriteAt(i, Buffer[i]);
	}

	// Copy second half
	for (size_t i = 0; i < remainingSize; i++)
	{
		arr->WriteAt(halfSize + i, Buffer[halfSize + i]);
	}

	static auto addr = (reinterpret_cast<AssetBundle * (*)(il2cppArray<unsigned char>*, unsigned int Crc32)>(detail::resolve_icall(_("UnityEngine.AssetBundle::LoadFromMemory_Internal"))));
	if (!Memory::IsValidCheck(addr))
		return {};


	static auto func_info = detail::g_uwd_caller->generate(addr);
	return detail::g_uwd_caller->call<AssetBundle*>(&func_info, (void*)arr, 0U);
}

AssetBundle* AssetBundle::LoadFromFile(UnityString* path, unsigned int crc, unsigned int offset)
{
	ILCall(AssetBundle*, AssetBundle * (*)(UnityString*), "AssetBundle", "LoadFromFile", 1, "UnityEngine", path);

	//static const auto ActiveSelf = *reinterpret_cast<AssetBundle * (**)(string_t*)>(il2cpp::search::FindMethod(_("AssetBundle"), _("LoadFromFile"), 1, _(""), _("UnityEngine")));
	//if (!Memory::IsValidCheck(ActiveSelf))
	//	return {};

	//static auto func_info = il2cpp::detail::g_uwd_caller->generate(ActiveSelf);
	//// AssetBundle* out;
	//return il2cpp::detail::g_uwd_caller->call<AssetBundle*>(&func_info, path);
}

static const unsigned char base64_table[256] = {
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,62,64,64,64,63,52,53,54,55,56,57,58,59,60,61,64,64,64,0,64,64,
	64,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,64,64,64,64,64,
	64,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,
	64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64
};

bool base64_decode(const char* input, size_t in_len, std::vector<uint8_t>& out) {
	if (!input || in_len == 0)
		return false;

	out.clear();
	out.reserve(in_len * 3 / 4);

	uint32_t buffer = 0;
	int bits_collected = 0;

	for (size_t i = 0; i < in_len; ++i) {
		unsigned char c = input[i];
		if (c == '=')
			break;

		unsigned char value = base64_table[c];
		if (value == 64)
			continue; // ignore invalid characters

		buffer = (buffer << 6) | value;
		bits_collected += 6;

		if (bits_collected >= 8) {
			bits_collected -= 8;
			out.push_back(static_cast<uint8_t>((buffer >> bits_collected) & 0xFF));
		}
	}

	return true;
}
bool Base64::IsBase64(uint8_t c)
{
	return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || (c == '+') || (c == '/'));
}

void Base64::Decode(const char* encodedStr, int in_len, std::vector<uint8_t>& out)
{
	static const std::string base64_chars = _("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");

	int  i = 0;
	int  j = 0;
	int  in_ = 0;
	uint8_t char_array_4[4], char_array_3[3];

	while (in_len-- && (encodedStr[in_] != '=') && Base64::IsBase64(encodedStr[in_]))
	{
		char_array_4[i++] = encodedStr[in_];
		in_++;
		if (i == 4)
		{
			for (i = 0; i < 4; i++)
				char_array_4[i] = base64_chars.find(char_array_4[i]);

			char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
			char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
			char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

			for (i = 0; (i < 3); i++)
				out.push_back(char_array_3[i]);
			i = 0;
		}
	}

	if (i)
	{
		for (j = i; j < 4; j++)
			char_array_4[j] = 0;

		for (j = 0; j < 4; j++)
			char_array_4[j] = base64_chars.find(char_array_4[j]);

		char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
		char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
		char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

		for (j = 0; (j < i - 1); j++)
			out.push_back(char_array_3[j]);
	}

	out.push_back(0);
	out.push_back(0);
}

std::string Base64::Encode(const std::vector<uint8_t>& data)
{
	static constexpr char sEncodingTable[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
											  'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
											  'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
											  'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
											  '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/' };

	size_t      in_len = data.size();
	size_t      out_len = 4 * ((in_len + 2) / 3);
	std::string ret(out_len, '\0');
	size_t      i;
	char* p = const_cast<char*>(ret.c_str());

	for (i = 0; i < in_len - 2; i += 3)
	{
		*p++ = sEncodingTable[(data[i] >> 2) & 0x3F];
		*p++ = sEncodingTable[((data[i] & 0x3) << 4) | ((int)(data[i + 1] & 0xF0) >> 4)];
		*p++ = sEncodingTable[((data[i + 1] & 0xF) << 2) | ((int)(data[i + 2] & 0xC0) >> 6)];
		*p++ = sEncodingTable[data[i + 2] & 0x3F];
	}
	if (i < in_len)
	{
		*p++ = sEncodingTable[(data[i] >> 2) & 0x3F];
		if (i == (in_len - 1))
		{
			*p++ = sEncodingTable[((data[i] & 0x3) << 4)];
			*p++ = '=';
		}
		else
		{
			*p++ = sEncodingTable[((data[i] & 0x3) << 4) | ((int)(data[i + 1] & 0xF0) >> 4)];
			*p++ = sEncodingTable[((data[i + 1] & 0xF) << 2)];
		}
		*p++ = '=';
	}

	return ret;
}

AssetDownloader::AssetDownloader()
{
	auto crtbaseModule = LI_MODULE("steam_api64.dll");

	m_pSteamClient = LI_FN(SteamClient).in_safe(crtbaseModule.get())();
	pHSteamUser = LI_FN(SteamAPI_GetHSteamUser).in_safe(crtbaseModule.get())();
	pHSteamPipe = LI_FN(SteamAPI_GetHSteamPipe).in_safe(crtbaseModule.get())();
	m_pSteamHTTP = m_pSteamClient->GetISteamHTTP(pHSteamUser, pHSteamPipe, _("STEAMHTTP_INTERFACE_VERSION003"));
	steamUtils = m_pSteamClient->GetISteamUtils(pHSteamPipe, _(STEAMUTILS_INTERFACE_VERSION));
}

AssetDownloader::~AssetDownloader()
{
	auto crtbaseModule = LI_MODULE("steam_api64.dll");

	// Null checks are optional if you're sure they're always valid
	m_pSteamHTTP = nullptr;
	steamUtils = nullptr;

	// Optionally call SteamAPI_Shutdown if your app initialized the SteamAPI
	// (only do this if your code is responsible for SteamAPI_Init)
	LI_FN(SteamAPI_Shutdown).in_safe(crtbaseModule.get())();
}


bool AssetDownloader::GetFont(std::vector<uint8_t>& fntOut, uint64_t hashedName)
{
	//if (fntOut.size() > 0)
	//	return true;

	static HTTPRequestHandle m_pRequest;
	static SteamAPICall_t    m_pCallHandle;
	static bool              m_bResult;
	char                     buff[192]{};

	std::string tmp;

	if (!m_pRequest || !m_bResult)
	{
		sprintf_s(buff, _("https://rustware.store/dll_api753.php?karbanatek=%llu&spenat=%llu"), 42,
			hashedName);

		m_pRequest = m_pSteamHTTP->CreateHTTPRequest(k_EHTTPMethodGET, buff);

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Secret"),
			_("1fd4d7fe52a6df8a9cea5ab8d6ab92f49ae4ba35117535b79de955193a234880"));

		m_pSteamHTTP->SetHTTPRequestHeaderValue(m_pRequest, _("CF-Access-Client-Id"),
			_("91b79532612ff1c20ffdba2b4e6a5be9.access"));

		m_bResult = m_pSteamHTTP->SendHTTPRequest(m_pRequest, &m_pCallHandle);
	}

	uint32 m_nBodySize = 0;
	m_pSteamHTTP->GetHTTPResponseBodySize(m_pRequest, &m_nBodySize);
	if (m_nBodySize != 0)
	{
		tmp.resize(m_nBodySize + 1);
		m_pSteamHTTP->GetHTTPResponseBodyData(m_pRequest, (unsigned char*)tmp.data(), m_nBodySize);
		m_pSteamHTTP->ReleaseHTTPRequest(m_pRequest);

		base64_decode(tmp.c_str(), tmp.length(), fntOut);
	}
	else
	{
		return false;
	}

	tmp.clear();
	m_pRequest = 0;
	m_pCallHandle = 0;
	m_bResult = false;
	return true;
}

bool myIsAlnum(char c) {
	// Check if c is a digit
	if (c >= '0' && c <= '9') return true;
	// Check if c is an uppercase letter
	if (c >= 'A' && c <= 'Z') return true;
	// Check if c is a lowercase letter
	if (c >= 'a' && c <= 'z') return true;
	return false;
}
static const std::string base64_chars4 =
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789+/";

inline bool is_base644(unsigned char c) {
	return (myIsAlnum(c) || (c == '+') || (c == '/'));
}

std::string base64_decode_string(const std::string& encoded) {
	size_t in_len = encoded.size();
	size_t i = 0;
	size_t j = 0;
	int in_ = 0;
	unsigned char char_array_4[4], char_array_3[3];
	std::string ret;

	while (in_len-- && (encoded[in_] != '=') && is_base644(encoded[in_])) {
		char_array_4[i++] = encoded[in_]; in_++;
		if (i == 4) {
			for (i = 0; i < 4; i++)
				char_array_4[i] = static_cast<unsigned char>(base64_chars4.find(char_array_4[i]));

			char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
			char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
			char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

			for (i = 0; i < 3; i++)
				ret += char_array_3[i];
			i = 0;
		}
	}

	if (i) {
		for (j = i; j < 4; j++)
			char_array_4[j] = 0;

		for (j = 0; j < 4; j++)
			char_array_4[j] = static_cast<unsigned char>(base64_chars4.find(char_array_4[j]));

		char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
		char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
		char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

		for (j = 0; j < i - 1; j++) ret += char_array_3[j];
	}

	return ret;
}
void AssetDownloader::SendRequest(
	std::string& outJson,
	std::string hashName
) {
	static HTTPRequestHandle m_pRequest = 0;
	static SteamAPICall_t    m_pCallHandle = 0;
	static bool              m_bResult = false;
	char                     buff[192]{};

	std::string tmp;

	if (!m_pRequest || !m_bResult) {
		sprintf_s(buff, _("https://www.rustware.store/dll_api/index.php?karbanatek=64&steamID=%s"),
			hashName.c_str());

		m_pRequest = m_pSteamHTTP->CreateHTTPRequest(k_EHTTPMethodGET, buff);

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Secret"),
			_("fbf068466f71fb92f7c35ffddfd4d2e340ab6c96bdf22dd2bcc699ebee4ea604"));

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Id"),
			_("fe9fecbdf3fa37590efc008866996824.access"));

		m_bResult = m_pSteamHTTP->SendHTTPRequest(m_pRequest, &m_pCallHandle);
	}

	if (!m_bResult) {
		outJson.clear();
		return;
	}

	uint32 bodySize = 0;

	// Loop until body is available
	while (bodySize == 0) {
		m_pSteamHTTP->GetHTTPResponseBodySize(m_pRequest, &bodySize);
	}

	tmp.resize(bodySize + 1);
	m_pSteamHTTP->GetHTTPResponseBodyData(m_pRequest, (unsigned char*)tmp.data(), bodySize);
	m_pSteamHTTP->ReleaseHTTPRequest(m_pRequest);

	outJson = base64_decode_string(tmp.c_str());

	tmp.clear();
	m_pRequest = 0;
	m_pCallHandle = 0;
	m_bResult = false;
	//return true;
	//static HTTPRequestHandle m_pRequest = 0;
	//static SteamAPICall_t m_pCallHandle = 0;
	//static bool m_bResult = false;

	//if (!m_pRequest || !m_bResult) {
	//	char urlBuff[256]{};
	//	sprintf_s(urlBuff, "%s?karbanatek=%llu&steamID=%s", baseUrl.c_str(), karbanatek, hashName.c_str());

	//	m_pRequest = m_pSteamHTTP->CreateHTTPRequest(k_EHTTPMethodGET, urlBuff);

	//	m_pSteamHTTP->SetHTTPRequestHeaderValue(m_pRequest, header1.first.c_str(), header1.second.c_str());
	//	m_pSteamHTTP->SetHTTPRequestHeaderValue(m_pRequest, header2.first.c_str(), header2.second.c_str());

	//	m_bResult = m_pSteamHTTP->SendHTTPRequest(m_pRequest, &m_pCallHandle);
	//}

	//uint32_t bodySize = 0;
	//m_pSteamHTTP->GetHTTPResponseBodySize(m_pRequest, &bodySize);

	//if (bodySize > 0) {
	//	std::string tmp;
	//	tmp.resize(bodySize + 1);

	//	m_pSteamHTTP->GetHTTPResponseBodyData(m_pRequest, reinterpret_cast<unsigned char*>(tmp.data()), bodySize);
	//	m_pSteamHTTP->ReleaseHTTPRequest(m_pRequest);
	//	Log("\n tmp - %s", tmp.c_str());
	//	outJson = base64_decode_string(tmp.c_str());
	//	//base64_decode(tmp.c_str(), tmp.length(), bndlOut);
	//}

	//// Reset request state
	//m_pRequest = 0;
	//m_pCallHandle = 0;
	//m_bResult = false;
}
void AssetDownloader::SendRequest3(
	std::vector<uint8_t>& outJson,
	int seed,
	int size
) {
	static HTTPRequestHandle m_pRequest = 0;
	static SteamAPICall_t    m_pCallHandle = 0;
	static bool              m_bResult = false;
	char                     buff[192]{};

	std::string tmp;

	if (!m_pRequest || !m_bResult) {
		sprintf_s(buff, _("https://rustware.store/map_esp/index.php?seed=%llu&size=%llu"),
			seed, size);

		m_pRequest = m_pSteamHTTP->CreateHTTPRequest(k_EHTTPMethodGET, buff);

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Secret"),
			_("fbf068466f71fb92f7c35ffddfd4d2e340ab6c96bdf22dd2bcc699ebee4ea604"));

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Id"),
			_("fe9fecbdf3fa37590efc008866996824.access"));

		m_bResult = m_pSteamHTTP->SendHTTPRequest(m_pRequest, &m_pCallHandle);
	}

	if (!m_bResult) {
		outJson.clear();
		return;
	}

	uint32 bodySize = 0;

	// Loop until body is available
	while (bodySize == 0) {
		m_pSteamHTTP->GetHTTPResponseBodySize(m_pRequest, &bodySize);
	}

	tmp.resize(bodySize + 1);
	m_pSteamHTTP->GetHTTPResponseBodyData(m_pRequest, (unsigned char*)tmp.data(), bodySize);
	m_pSteamHTTP->ReleaseHTTPRequest(m_pRequest);

	//outJson = base64_decode_string(tmp.c_str());
	base64_decode(tmp.c_str(), tmp.length(), outJson);

	tmp.clear();
	m_pRequest = 0;
	m_pCallHandle = 0;
	m_bResult = false;
}
bool AssetDownloader::GetBundle(std::vector<uint8_t>& bndlOut, uint64_t hashName)
{

	static HTTPRequestHandle m_pRequest;
	static SteamAPICall_t    m_pCallHandle;
	static bool              m_bResult;
	char                     buff[192]{};

	std::string tmp;

	if (!m_pRequest || !m_bResult)
	{
		sprintf_s(buff, _("https://rustware.store/dll_api753.php?karbanatek=%llu&spenat=%llu"), 42,
			hashName);

		m_pRequest = m_pSteamHTTP->CreateHTTPRequest(k_EHTTPMethodGET, buff);

		m_pSteamHTTP->SetHTTPRequestHeaderValue(
			m_pRequest, _("CF-Access-Client-Secret"),
			_("fbf068466f71fb92f7c35ffddfd4d2e340ab6c96bdf22dd2bcc699ebee4ea604"));

		m_pSteamHTTP->SetHTTPRequestHeaderValue(m_pRequest, _("CF-Access-Client-Id"),
			_("fe9fecbdf3fa37590efc008866996824.access"));

		m_bResult = m_pSteamHTTP->SendHTTPRequest(m_pRequest, &m_pCallHandle);
	}

	uint32 m_nBodySize = 0;
	m_pSteamHTTP->GetHTTPResponseBodySize(m_pRequest, &m_nBodySize);
	if (m_nBodySize != 0)
	{
		tmp.resize(m_nBodySize + 1);
		m_pSteamHTTP->GetHTTPResponseBodyData(m_pRequest, (unsigned char*)tmp.data(), m_nBodySize);
		m_pSteamHTTP->ReleaseHTTPRequest(m_pRequest);

		base64_decode(tmp.c_str(), tmp.length(), bndlOut);
	}
	else
	{
		return false;
	}

	tmp.clear();
	m_pRequest = 0;
	m_pCallHandle = 0;
	m_bResult = false;
	return true;
}
static const int B64index[256] = {
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,62,0,0,0,63,52,53,54,55,56,57,58,59,60,61,0,0,0,64,0,0,
	0,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,0,0,0,0,0,
	0,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51
};
std::vector<unsigned char> base64_decode(const std::string& input) {
	std::vector<unsigned char> out;
	out.reserve(input.size() * 3 / 4);

	int val = 0, valb = -8;
	for (unsigned char c : input) {
		if (B64index[c] == 0 && c != 'A') continue; // skip invalid chars/newlines
		val = (val << 6) + B64index[c];
		valb += 6;
		if (valb >= 0) {
			out.push_back((val >> valb) & 0xFF);
			valb -= 8;
		}
	}
	return out;
}

bool AssetDownloader::GetAssetBundle(std::vector<uint8_t>& BundleOutBytes, AssetBundle*& bundleOut, uint64_t hashedName, float delay)
{
	if (Memory::IsValidCheck(bundleOut))
		return false;


	static float send_time = Time::GetRealtimeSinceStartup();
	float current_time = Time::GetRealtimeSinceStartup();

	bool HasDownloaded = false;

	if (current_time - send_time > delay && !Memory::IsValidCheck(bundleOut))
	{
		HasDownloaded = GetBundle(BundleOutBytes, hashedName);
		send_time = current_time;
		//
	}

	if (HasDownloaded && !Memory::IsValidCheck(bundleOut))
	{
		bundleOut = AssetBundle().LoadFromMemory(BundleOutBytes.data(), BundleOutBytes.size());
		if (Memory::IsValidCheck(bundleOut))
			return true;

		return false;
	}

	return false;
}

bool AssetDownloader::LoadBundleIfNeeded(std::vector<uint8_t>& bundleBytes, AssetBundle*& bundleOut, uint64_t hashedName, float delay)
{
	// Return true if bundle already loaded
	if (loadedBundles.count(hashedName) && loadedBundles[hashedName])
		return true;

	bool success = GetAssetBundle(bundleBytes, bundleOut, hashedName, delay);
	loadedBundles[hashedName] = success;
	return success;
}

std::unordered_map<uint64_t, std::vector<uint8_t>> fontCache;

bool AssetDownloader::LoadFontIfNeeded(std::vector<uint8_t>& fontBuffer, uint64_t hashedName)
{
	auto it = fontCache.find(hashedName);
	if (it != fontCache.end()) {
		fontBuffer = it->second; // return a copy of the cached font
		return true;
	}

	std::vector<uint8_t> tempFont;
	bool success = GetFont(tempFont, hashedName);
	if (success) {
		fontCache[hashedName] = tempFont;
		fontBuffer = std::move(tempFont);
	}

	return success;
}

bool AssetDownloader::SetupAllBundles()
{
	bool allSuccess = true;

	//allSuccess &= LoadFontIfNeeded(espfont, 3956812385);
	//allSuccess &= LoadFontIfNeeded(tahoma, 2452838912492);
	//allSuccess &= LoadFontIfNeeded(icoin, 2959991285862);
	//allSuccess &= LoadFontIfNeeded(icons2, 359368121186);
	//allSuccess &= LoadFontIfNeeded(verdana_font, 195533861);
	//allSuccess &= LoadFontIfNeeded(aether_icon_b, 52542821254);
	////allSuccess &= LoadFontIfNeeded(aether_icon_a, 673211673);

	allSuccess &= LoadBundleIfNeeded(MenuAssetBundle, Core::MenuBundle, 382582352835, 2.f);
	//Log("\n Core::MenuBundle - 0x%X", Core::MenuBundle);
	allSuccess &= LoadBundleIfNeeded(AetherIconBundle, Core::AetherIconBundle, 2956829936, 2.5f);
	//allSuccess &= LoadBundleIfNeeded(FluentChamBundle, Core::ChamBundle, 1838852881, 2.5f);

	// Add more fonts or bundles here:
	// allSuccess &= LoadFontIfNeeded(otherFontBuffer, otherHashedName);

	return allSuccess;
}

void AssetBundle::Unload(bool all)
{
	ILCall(void, void(*)(AssetBundle*, bool), "AssetBundle", "Unload", 1, "UnityEngine", this, all);
}

Shader* AssetBundle::LoadAsset(UnityString* str, const char* klass, const char* namespacez)
{
	static uintptr_t shaderClassTypeObject = 0x402402;

	if (shaderClassTypeObject == 0x402402)
	{
		auto shaderClass = il2cpp::FindClass(klass, namespacez);
		auto shaderClassType = detail::class_get_type(shaderClass);
		shaderClassTypeObject = detail::type_get_object(shaderClassType);
	}

	ILCall(Shader*, Shader * (*)(AssetBundle*, UnityString*, uintptr_t), "AssetBundle", "LoadAsset_Internal", 2, "UnityEngine", this, str, shaderClassTypeObject);
}

void AssetDownloader::ClearAllCachedMemory()
{
	MenuAssetBundle.clear();
	AetherIconBundle.clear();
	FluentChamBundle.clear();
	espfont.clear();
	icoin.clear();
	icons2.clear();
	verdana_font.clear();
	aether_icon_b.clear();
	aether_icon_a.clear();
	pixel_font2.clear();
}

