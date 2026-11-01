#include "Public/Aes.h"

bool Aes::SetupHooks(PE Module)
{
	if (!Module.IsValid()) return false;
	if (!Settings::DumpAesKey) return false;

	PE::HookFunction(Module.FindExportedFunction(RegisterEncryptionKeyCallbackName), RegisterEncryptionKeyCallback, nullptr);
}

void Aes::GenerateAes(std::string OutPutFileName)
{
    if (!Settings::DumpAesKey) return;

    std::ofstream FileOutPut(OutPutFileName);
    std::string Json = "{ \"MainAes\": \"" + MainAesKey + "\" }";

    FileOutPut.write(Json.c_str(), Json.length());
    FileOutPut.close();

    std::cout << "Wrote " << OutPutFileName <<  " file to: " << (std::filesystem::current_path() / OutPutFileName).string() << "\n";
}

void Aes::RegisterEncryptionKeyCallback(void(*KeyCallback)(void*))
{
    static const char hex_chars[] = "0123456789ABCDEF";

    char AesKey[32];
    KeyCallback(AesKey);

    std::string sAesKey = "0x";

    for (int i = 0; i < 32; i++) {
        sAesKey += hex_chars[(AesKey[i] >> 4) & 0x0F];
        sAesKey += hex_chars[AesKey[i] & 0x0F];
    }

    std::cout << "Found Aes Key: " << sAesKey << "\n";
    MainAesKey = sAesKey;
}

