/*
	This file lists external prebuilt libraries that this library depends on
*/

#pragma once

// External Libraries
//===================

#if defined( EAE6320_PLATFORM_WINDOWS )
	#define NOMINMAX
	#include <xaudio2.h>
	#include <x3daudio.h>
	#include <combaseapi.h>
	#pragma comment(lib, "XAudio2.lib")
	#pragma comment(lib, "ole32.lib")
#endif
