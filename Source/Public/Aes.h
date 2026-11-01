#pragma once
#include <filesystem>
#include <sstream>
#include <fstream>
#include "PE.h"
#include "Settings.h"

class Aes
{
public:
	static bool SetupHooks(PE Module);
	static void GenerateAes(std::string OutPutFileName);

private:
	static void RegisterEncryptionKeyCallback(void(*KeyCallback)(void*));
	static inline const char* RegisterEncryptionKeyCallbackName = "?RegisterEncryptionKeyCallback@@YAXP6AXQEAE@Z@Z";

	static inline std::string MainAesKey;
};