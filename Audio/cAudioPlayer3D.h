#ifndef EAE6320_AUDIO_PLAYER_3D_H
#define EAE6320_AUDIO_PLAYER_3D_H

#include "cAudioPlayer.h"
#include "sAudio3DSettings.h"

#include <Engine/Math/cQuaternion.h>
#include <Engine/Math/sVector.h>
#include <Engine/Results/Results.h>

#if defined( EAE6320_PLATFORM_WINDOWS )
	#include <xaudio2.h>
	#include <x3daudio.h>
#endif

namespace eae6320
{
	namespace Audio
	{
		class cAudioPlayer3D : public cAudioPlayer
		{
		public:
			static cResult Create(cAudioPlayer3D*& o_audioPlayer3D, cAudioClip* i_clip);

            void SetPositionAndOrientation(const Math::sVector& i_position, const Math::cQuaternion& i_orientation, const Math::sVector& i_velocity);
			virtual void Update(const float i_elapsedSecondCount_sinceLastUpdate) override;

			void SetAudio3DSettings(const sAudio3DSettings& i_attenuation);
			sAudio3DSettings GetAudio3DSettings() const;

		protected:
			// Initialize / Clean Up
			//----------------------
			cResult Initialize();
			cResult CleanUp();

			cAudioPlayer3D() = default;
			~cAudioPlayer3D() override = default;

            Math::sVector m_position;
			Math::sVector m_velocity;
            Math::cQuaternion m_orientation;
            sAudio3DSettings m_audio3DSettings;

#if defined( EAE6320_PLATFORM_WINDOWS )
			X3DAUDIO_EMITTER BuildX3DAudioEmitter() const;
#endif
		};
	}
}

#endif  // EAE6320_AUDIO_PLAYER_3D_H