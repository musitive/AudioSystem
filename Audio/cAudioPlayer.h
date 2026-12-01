#ifndef EAE6320_AUDIO_PLAYER_H
#define EAE6320_AUDIO_PLAYER_H

#include "cAudioClip.h"

#include <Engine/Results/Results.h>

#if defined(EAE6320_PLATFORM_WINDOWS)
	#include <xaudio2.h>
#endif

namespace eae6320
{
	namespace Audio
	{
		class cAudioPlayer
		{
		public:
			static cResult Create(cAudioPlayer*& o_audioPlayer, cAudioClip* i_clip);

			EAE6320_ASSETS_DECLAREDELETEDREFERENCECOUNTEDFUNCTIONS(cAudioPlayer);
			EAE6320_ASSETS_DECLAREREFERENCECOUNTINGFUNCTIONS();
			EAE6320_ASSETS_DECLAREREFERENCECOUNT();

		    cResult Play();
			cResult Pause();
			cResult Stop();
			bool IsPlaying() const;

			virtual void Update(const float i_elapsedSecondCount_sinceLastUpdate) { }

		protected:
			cResult Initialize();
			cResult CleanUp();

			cAudioPlayer() = default;
			virtual ~cAudioPlayer();

			cAudioClip* m_clip = nullptr;

#if defined(EAE6320_PLATFORM_WINDOWS)
    		IXAudio2SourceVoice* m_sourceVoice = nullptr;
			XAUDIO2_BUFFER m_buffer{};

			UINT32 GetChannelCount() const;
#endif
		};
	}
}

#endif  // EAE6320_AUDIO_PLAYER_H