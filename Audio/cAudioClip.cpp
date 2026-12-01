#include "cAudioClip.h"

#include <Engine/Logging/Logging.h>
#include <Engine/Platform/Platform.h>
#include <Engine/ScopeGuard/cScopeGuard.h>

#define fourccRIFF 'FFIR'
#define fourccDATA 'atad'
#define fourccFMT ' tmf'
#define fourccWAVE 'EVAW'

// https://migueahumada.github.io/blog/2025/Play-audio-xaudio2/#sleep-and-destroy-everything
eae6320::cResult eae6320::Audio::cAudioClip::Load(const std::string& i_path, cAudioClip*& o_audioClip)
{
    auto result = eae6320::Results::Success;

    o_audioClip = nullptr;
    eae6320::Audio::cAudioClip* clip = nullptr;

	cScopeGuard scopeGuard([&o_audioClip, &result, &clip]
		{
			if (result)
			{
				EAE6320_ASSERT(clip != nullptr);
				o_audioClip = clip;
			}
			else
			{
				if (clip)
				{
					clip->DecrementReferenceCount();
					clip = nullptr;
				}
				o_audioClip = nullptr;
			}
		});

	// Allocate a new audio clip
	{
		clip = new (std::nothrow) cAudioClip();
		if (!clip)
		{
			result = Results::OutOfMemory;
			EAE6320_ASSERTF(false, "Couldn't allocate memory for the audio clip");
			Logging::OutputError("Failed to allocate memory for the audio clip");
			return result;
		}
	}

    Platform::sDataFromFile dataFromFile;

    // Load the binary WAVE data
    {
        std::string errorMessage;
        if (!(result = Platform::LoadBinaryFile(i_path.c_str(), dataFromFile, &errorMessage)))
        {
            EAE6320_ASSERTF(false, errorMessage.c_str());
            Logging::OutputError("Failed to load audio clip from file %s: %s", i_path.c_str(), errorMessage.c_str());
            return result;
        }
    }

    // Copy data from the binary file
    auto currentOffset = reinterpret_cast<uintptr_t>(dataFromFile.data);
    const auto finalOffset = currentOffset + dataFromFile.size;

    const auto riff = *reinterpret_cast<uint32_t*>(currentOffset);
    currentOffset += sizeof(riff);

    const auto unknown = *reinterpret_cast<uint32_t*>(currentOffset);
    currentOffset += sizeof(unknown);

    const auto wave = *reinterpret_cast<uint32_t*>(currentOffset);
    currentOffset += sizeof(wave);

    while (currentOffset < finalOffset)
    {
        uint32_t chunkID = *reinterpret_cast<uint32_t*>(currentOffset);
        currentOffset += sizeof(chunkID);

        uint32_t chunkSize = *reinterpret_cast<uint32_t*>(currentOffset);
        currentOffset += sizeof(chunkSize);

        auto subOffset = currentOffset;

        switch (chunkID)
        {
        case fourccFMT:
            clip->m_format.encoding = *reinterpret_cast<uint16_t*>(subOffset);
            subOffset += sizeof(clip->m_format.encoding);

            clip->m_format.channels = *reinterpret_cast<uint16_t*>(subOffset);
            subOffset += sizeof(clip->m_format.channels);

            clip->m_format.sampleRate = *reinterpret_cast<uint32_t*>(subOffset);
            subOffset += sizeof(clip->m_format.sampleRate);

            clip->m_format.bytesPerSecond = *reinterpret_cast<uint32_t*>(subOffset);
            subOffset += sizeof(clip->m_format.bytesPerSecond);

            clip->m_format.blockAlign = *reinterpret_cast<uint16_t*>(subOffset);
            subOffset += sizeof(clip->m_format.blockAlign);

            clip->m_format.bitsPerSample = *reinterpret_cast<uint16_t*>(subOffset);
            subOffset += sizeof(clip->m_format.bitsPerSample);

            break;
        case fourccDATA:
            clip->data.insert(clip->data.end(), reinterpret_cast<uint8_t*>(currentOffset), reinterpret_cast<uint8_t*>(currentOffset) + chunkSize);
            break;
        default:
            break;
        }

        currentOffset += chunkSize;
    }

    return result;
}

eae6320::cResult eae6320::Audio::cAudioClip::Initialize()
{
    auto result = eae6320::Results::Success;

    return result;
}

eae6320::cResult eae6320::Audio::cAudioClip::CleanUp()
{
    auto result = eae6320::Results::Success;

    return result;
}

eae6320::Audio::cAudioClip::~cAudioClip()
{
	EAE6320_ASSERT(m_referenceCount == 0);
	//s_shaderTracker.RemoveShader(this);
	const auto result = CleanUp();
	EAE6320_ASSERT(result);
}

const eae6320::Audio::sAudioFormat& eae6320::Audio::cAudioClip::GetFormat() const
{
    return m_format;
}

const uint8_t* eae6320::Audio::cAudioClip::GetData() const
{
    return data.data();
}

uint32_t eae6320::Audio::cAudioClip::GetDataSize() const
{
    return static_cast<uint32_t>(data.size());
}

bool eae6320::Audio::cAudioClip::DoesLoop() const
{
    return m_loop;
}

float eae6320::Audio::cAudioClip::GetVolume() const
{
    return m_volume;
}

void eae6320::Audio::cAudioClip::SetLoop(bool i_loop)
{
    m_loop = i_loop;
}

void eae6320::Audio::cAudioClip::SetVolume(float i_volume)
{
    m_volume = i_volume;
}