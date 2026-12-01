#ifndef EAE6320_SATTENUATION_H
#define EAE6320_SATTENUATION_H

#include <Engine/Results/Results.h>

#include <string>

namespace eae6320
{
	namespace Audio
	{
		struct sAudio3DSettings
		{
			float channelRadius = 0.5f;
			float curveDistanceScaler = 10.0f;
			float dopplerScaler = 1.0f;
			
			static cResult Load(const std::string& i_path, sAudio3DSettings& o_attenuation);
		};
	}
}

#endif // EAE6320_SATTENUATION_H