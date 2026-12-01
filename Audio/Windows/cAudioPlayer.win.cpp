#include "../cAudioPlayer.h"
#include "../Audio.h"
#include "ExternalLibraries.win.h"

#include <Engine/Logging/Logging.h>
#include <Engine/ScopeGuard/cScopeGuard.h>

eae6320::cResult eae6320::Audio::cAudioPlayer::Create(cAudioPlayer*& o_audioPlayer, cAudioClip* i_clip)
{
	auto result = eae6320::Results::Success;

	o_audioPlayer = nullptr;
	eae6320::Audio::cAudioPlayer* player = nullptr;

	cScopeGuard scopeGuard([&o_audioPlayer, &result, &player]
		{
			if (result)
			{
				EAE6320_ASSERT(player != nullptr);
				o_audioPlayer = player;
			}
			else
			{
				if (player)
				{
					player->DecrementReferenceCount();
					player = nullptr;
				}
				o_audioPlayer = nullptr;
			}
		});

	// Allocate a new audio player
	{
		player = new (std::nothrow) cAudioPlayer();
		if (!player)
		{
			result = Results::OutOfMemory;
			EAE6320_ASSERTF(false, "Couldn't allocate memory for the audio player");
			Logging::OutputError("Failed to allocate memory for the audio player");
			return result;
		}
	}

	if (!i_clip) return result;

	i_clip->IncrementReferenceCount();
	player->m_clip = i_clip;

	player->m_buffer.pAudioData = i_clip->GetData();
	player->m_buffer.AudioBytes = static_cast<uint32_t>(i_clip->GetDataSize());
	player->m_buffer.Flags = XAUDIO2_END_OF_STREAM;

	eae6320::Audio::sAudioFormat format = i_clip->GetFormat();
	WAVEFORMATEX waveFormat = eae6320::Audio::ConvertAudioFormatToWaveFormatEx(format);
	
	eae6320::Audio::AudioSingleton& audioSingleton = eae6320::Audio::AudioSingleton::GetInstance();
	if (!(result = audioSingleton.CreateSourceVoice(&player->m_sourceVoice, reinterpret_cast<WAVEFORMATEX*>(&waveFormat))))
	{
		return result;
	}
	
	return result;
}

eae6320::cResult eae6320::Audio::cAudioPlayer::Play()
{
	if (m_sourceVoice)
	{
		HRESULT hr = m_sourceVoice->Stop(0, 0);
		if (FAILED(hr)) return eae6320::Results::Failure;

		m_buffer.LoopCount = m_clip->DoesLoop() ? XAUDIO2_LOOP_INFINITE : 0;
		
		XAUDIO2_VOICE_STATE state;
		m_sourceVoice->GetState(&state);
		if (state.BuffersQueued == 0)
		{
			hr = m_sourceVoice->SubmitSourceBuffer(&m_buffer);
			if (FAILED(hr)) return eae6320::Results::Failure;
		}

		hr = m_sourceVoice->Start();
		if (FAILED(hr)) return eae6320::Results::Failure;

		hr = m_sourceVoice->SetVolume(m_clip->GetVolume());
        if (FAILED(hr)) return eae6320::Results::Failure;
	}

	return eae6320::Results::Success;
}

eae6320::cResult eae6320::Audio::cAudioPlayer::Pause()
{
	if (m_sourceVoice)
	{
		HRESULT hr = m_sourceVoice->Stop();
		if (FAILED(hr)) return eae6320::Results::Failure;
	}

	return eae6320::Results::Success;
}

eae6320::cResult eae6320::Audio::cAudioPlayer::Stop()
{
	if (m_sourceVoice)
	{
		HRESULT hr = m_sourceVoice->Stop();
		if (FAILED(hr)) return eae6320::Results::Failure;
		hr = m_sourceVoice->FlushSourceBuffers();
		if (FAILED(hr)) return eae6320::Results::Failure;
	}

	return eae6320::Results::Success;
}

bool eae6320::Audio::cAudioPlayer::IsPlaying() const
{
	if (m_sourceVoice)
	{
		XAUDIO2_VOICE_STATE state;
		m_sourceVoice->GetState(&state);
		return state.BuffersQueued > 0;
	}
	return false;
}

eae6320::cResult eae6320::Audio::cAudioPlayer::Initialize()
{
	auto result = eae6320::Results::Success;

	return result;
}

eae6320::cResult eae6320::Audio::cAudioPlayer::CleanUp()
{
	auto result = eae6320::Results::Success;

	if (m_sourceVoice)
	{
		m_sourceVoice->DestroyVoice();
		m_sourceVoice = nullptr;
	}

	if (m_clip)
	{
		m_clip->DecrementReferenceCount();
		m_clip = nullptr;
	}

	return result;
}

eae6320::Audio::cAudioPlayer::~cAudioPlayer()
{
	EAE6320_ASSERT(m_referenceCount == 0);
	//s_shaderTracker.RemoveShader(this);
	const auto result = CleanUp();
	EAE6320_ASSERT(result);
}

UINT32 eae6320::Audio::cAudioPlayer::GetChannelCount() const
{
	XAUDIO2_VOICE_DETAILS sourceVoiceDetails;
	m_sourceVoice->GetVoiceDetails(&sourceVoiceDetails);
	return sourceVoiceDetails.InputChannels;
}