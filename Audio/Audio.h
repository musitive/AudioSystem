/*
	This file declares the external interface for the audio system
*/

#ifndef EAE6320_AUDIO_H
#define EAE6320_AUDIO_H

// Includes
//=========

#include "sAudioFormat.h"

#include <Engine/Math/cQuaternion.h>
#include <Engine/Math/sVector.h>
#include <Engine/Results/Results.h>

#if defined( EAE6320_PLATFORM_WINDOWS )
	#include "Windows/ExternalLibraries.win.h"
#endif

// Interface
//==========

namespace eae6320
{
	namespace Audio
	{
		// Singleton info: https://stackoverflow.com/questions/1008019/how-do-you-implement-the-singleton-design-pattern
		class AudioSingleton
		{
			public:
				static AudioSingleton& GetInstance()
				{
					static AudioSingleton instance;
					return instance;
				}

			private:
				AudioSingleton() {};

			public:
				AudioSingleton(AudioSingleton const&) = delete;
				void operator=(AudioSingleton const&) = delete;

				// Initialize / Clean Up
				//----------------------
				cResult Initialize();
				cResult CleanUp();

				// Listener data submission
				// ------------------------
				void UpdateListenerPositionAndOrientation(const Math::sVector& i_position, const Math::cQuaternion& i_orientation, const Math::sVector& i_velocity);
				Math::sVector GetListenerPosition() const { return m_listenerPosition; }
				Math::cQuaternion GetListenerOrientation() const { return m_listenerOrientation; }

#if defined( EAE6320_PLATFORM_WINDOWS )
			public:
				X3DAUDIO_LISTENER BuildX3DAudioListener() const;
				cResult CreateSourceVoice(IXAudio2SourceVoice** o_sourceVoice, WAVEFORMATEX* i_waveFormat);
				UINT32 GetChannelCount() const;

				IXAudio2* xAudio2 = nullptr;
				IXAudio2MasteringVoice* xAudio2MasteringVoice = nullptr;
				X3DAUDIO_HANDLE x3DAudio{};
#endif

			private:
				Math::sVector m_listenerPosition;
				Math::sVector m_listenerVelocity;
				Math::cQuaternion m_listenerOrientation;
		};

#if defined( EAE6320_PLATFORM_WINDOWS )
		WAVEFORMATEX ConvertAudioFormatToWaveFormatEx(const sAudioFormat& i_audioFormat);
#endif
	}
}

#endif	// EAE6320_AUDIO_H
