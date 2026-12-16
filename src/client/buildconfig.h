#pragma once

#include <windows.h>
#include <string>

#define MPSA_VERSION "0.1-RC"  
#define MPSA_BASE_DIR       "MPSA\\"
#define MPSA_SCREENS_DIR    "MPSA\\Screens\\"
#define MPSA_CONFIG_FILE    "MPSA\\mpsa.ini"	// in 0.2 add settings file

inline std::string GetGameRootDir()
{
	char szModulePath[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, szModulePath, MAX_PATH);

	std::string path(szModulePath);
	size_t lastSlash = path.find_last_of("\\/");
	if (lastSlash != std::string::npos)
		return path.substr(0, lastSlash + 1);

	return "";
}

inline std::string GetMPSAScreensDir()
{
	std::string root = GetGameRootDir();
	std::string baseDir = root + MPSA_BASE_DIR;
	std::string screensDir = root + MPSA_SCREENS_DIR;

	CreateDirectoryA(baseDir.c_str(), NULL);
	CreateDirectoryA(screensDir.c_str(), NULL);

	return screensDir;
}
