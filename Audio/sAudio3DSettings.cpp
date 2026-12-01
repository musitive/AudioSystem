#include "sAudio3DSettings.h"

#include <Engine/Asserts/Asserts.h>
#include <Engine/Platform/Platform.h>
#include <Engine/Logging/Logging.h>

eae6320::cResult eae6320::Audio::sAudio3DSettings::Load(const std::string& i_path, sAudio3DSettings& o_audio3DSettings)
{
	auto result = eae6320::Results::Success;

	Platform::sDataFromFile dataFromFile;

	// Load the binary mesh data
	{
		std::string errorMessage;
		if (!(result = Platform::LoadBinaryFile(i_path.c_str(), dataFromFile, &errorMessage)))
		{
			EAE6320_ASSERTF(false, errorMessage.c_str());
			Logging::OutputError("Failed to load shader from file %s: %s", i_path.c_str(), errorMessage.c_str());
			return result;
		}
	}

    // Copy data from the binary file
	constexpr size_t headerSize = sizeof(uint16_t) * 2;
	if (dataFromFile.size < headerSize)
	{
		result = eae6320::Results::InvalidFile;
		EAE6320_ASSERTF(false, "Mesh file is too small to contain a header");
		Logging::OutputError("Mesh file %s is too small to contain a header", i_path.c_str());
		return result;
	}

    auto currentOffset = reinterpret_cast<uintptr_t>(dataFromFile.data);
	const auto finalOffset = currentOffset + static_cast<uintptr_t>(dataFromFile.size);

	o_audio3DSettings.channelRadius = *reinterpret_cast<float*>(currentOffset);
	currentOffset += sizeof(float);
	o_audio3DSettings.curveDistanceScaler = *reinterpret_cast<float*>(currentOffset);
	currentOffset += sizeof(float);
	o_audio3DSettings.dopplerScaler = *reinterpret_cast<float*>(currentOffset);
	currentOffset += sizeof(float);

	return result;
}