#include "cAudioBuilder.h"

#include <Engine/Asserts/Asserts.h>
#include <Engine/Audio/sAudio3DSettings.h>
#include <Engine/Platform/Platform.h>
#include <Engine/Results/Results.h>
#include <Engine/ScopeGuard/cScopeGuard.h>
#include <External/Lua/Includes.h>
#include <Tools/AssetBuildLibrary/Functions.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace
{
	eae6320::cResult LoadAudioData(const char* const i_path, eae6320::Audio::sAudio3DSettings& o_attenuation);
	eae6320::cResult Load3DAudioSettings(lua_State& io_luaState, eae6320::Audio::sAudio3DSettings& o_attenuation);
	lua_Number LoadVariableNumber(lua_State& io_luaState, const std::string& key);
}

eae6320::cResult eae6320::Assets::cAudioBuilder::Build( const std::vector<std::string>& i_arguments )
{
	auto result = Results::Success;
	std::string errorMessage;

	// Check if the file is a WAV file
	auto extension = std::filesystem::path(m_path_source).extension().string();
	if (extension == ".wav")
	{
		if (!(result = Platform::CopyFile(m_path_source, m_path_target, false, true, &errorMessage)))
		{
			OutputErrorMessageWithFileInfo(m_path_source, "Couldn't copy to \"%s\": %s", m_path_target, errorMessage.c_str());
			return result;
		}

		return result;
	}

	// Otherwise, assume it's 3D audio settings
	eae6320::Audio::sAudio3DSettings attenuation;

	if (!(result = LoadAudioData(m_path_source, attenuation)))
	{
		OutputErrorMessageWithFileInfo(m_path_source, "Failed to load audio data");
		return result;
	}

	// Write out to the binary files
	{
		std::ofstream outfile(m_path_target, std::ofstream::binary);

		outfile.write(reinterpret_cast<const char*>(&attenuation.channelRadius), sizeof(attenuation.channelRadius));
		outfile.write(reinterpret_cast<const char*>(&attenuation.curveDistanceScaler), sizeof(attenuation.curveDistanceScaler));
		outfile.write(reinterpret_cast<const char*>(&attenuation.dopplerScaler), sizeof(attenuation.dopplerScaler));
		
		outfile.close();
	}

	return result;
}

namespace
{
	eae6320::cResult LoadAudioData(const char* const i_path, eae6320::Audio::sAudio3DSettings& o_attenuation)
	{
		auto result = eae6320::Results::Success;

		lua_State* luaState = nullptr;
		eae6320::cScopeGuard scopeGuard_onExit([&luaState]
			{
				if (luaState)
				{
					EAE6320_ASSERT(lua_gettop(luaState) == 0);

					lua_close(luaState);
					luaState = nullptr;
				}
			});
		{
			luaState = luaL_newstate();
			if (!luaState)
			{
				result = eae6320::Results::OutOfMemory;
				std::cerr << "Failed to create a new Lua state" << std::endl;
				return result;
			}
		}

		// Load the asset file as a "chunk",
		// meaning there will be a callable function at the top of the stack
		const auto stackTopBeforeLoad = lua_gettop(luaState);
		{
			const auto luaResult = luaL_loadfile(luaState, i_path);
			if (luaResult != LUA_OK)
			{
				result = eae6320::Results::Failure;
				std::cerr << lua_tostring(luaState, -1) << std::endl;
				// Pop the error message
				lua_pop(luaState, 1);
				return result;
			}
		}
		// Execute the "chunk", which should load the asset
		// into a table at the top of the stack
		{
			constexpr int argumentCount = 0;
			constexpr int returnValueCount = LUA_MULTRET;	// Return _everything_ that the file returns
			constexpr int noMessageHandler = 0;
			const auto luaResult = lua_pcall(luaState, argumentCount, returnValueCount, noMessageHandler);
			if (luaResult == LUA_OK)
			{
				// A well-behaved asset file will only return a single value
				const auto returnedValueCount = lua_gettop(luaState) - stackTopBeforeLoad;
				if (returnedValueCount == 1)
				{
					// A correct asset file _must_ return a table
					if (!lua_istable(luaState, -1))
					{
						result = eae6320::Results::InvalidFile;
						std::cerr << "Asset files must return a table (instead of a " <<
							luaL_typename(luaState, -1) << ")" << std::endl;
						// Pop the returned non-table value
						lua_pop(luaState, 1);
						return result;
					}
				}
				else
				{
					result = eae6320::Results::InvalidFile;
					std::cerr << "Asset files must return a single table (instead of " <<
						returnedValueCount << " values)" << std::endl;
					// Pop every value that was returned
					lua_pop(luaState, returnedValueCount);
					return result;
				}
			}
			else
			{
				result = eae6320::Results::InvalidFile;
				std::cerr << lua_tostring(luaState, -1) << std::endl;
				// Pop the error message
				lua_pop(luaState, 1);
				return result;
			}
		}

		eae6320::cScopeGuard scopeGuard_popAssetTable([luaState]
		{
			lua_pop(luaState, 1);
		});
		if (!(result = Load3DAudioSettings(*luaState, o_attenuation))) return result;

		return result;
	}

	eae6320::cResult Load3DAudioSettings(lua_State& io_luaState, eae6320::Audio::sAudio3DSettings& o_attenuation)
	{
		auto result = eae6320::Results::Success;

		o_attenuation.channelRadius = static_cast<float>(LoadVariableNumber(io_luaState, "channelRadius"));
		o_attenuation.curveDistanceScaler = static_cast<float>(LoadVariableNumber(io_luaState, "curveDistanceScaler"));
		o_attenuation.dopplerScaler = static_cast<float>(LoadVariableNumber(io_luaState, "dopplerScaler"));

		return result;
	}

	lua_Number LoadVariableNumber(lua_State& io_luaState, const std::string& key)
	{
		lua_pushstring(&io_luaState, key.c_str());
		lua_gettable(&io_luaState, -2);
		eae6320::cScopeGuard scopeGuard_popCoordinate([&io_luaState]
			{
				lua_pop(&io_luaState, 1);
			});
		return lua_tonumber(&io_luaState, -1);
	}
}