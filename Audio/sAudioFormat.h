#ifndef EAE6320_AUDIO_FORMAT_H
#define EAE6320_AUDIO_FORMAT_H

#include <cstdint>

namespace eae6320
{
	namespace Audio
	{
		struct sAudioFormat
		{
			uint16_t encoding = 0;
			uint16_t channels = 0;
			uint32_t sampleRate = 0;
			uint32_t bytesPerSecond = 0;
			uint16_t blockAlign = 0;
			uint16_t bitsPerSample = 0;
		};
	}
}

#endif // EAE6320_AUDIO_FORMAT_H