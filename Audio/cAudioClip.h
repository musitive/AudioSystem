#ifndef EAE6320_AUDIO_CLIP_H
#define EAE6320_AUDIO_CLIP_H

#include "./sAudioFormat.h"

#include <Engine/Assets/ReferenceCountedAssets.h>
#include <Engine/Math/cMatrix_transformation.h>
#include <Engine/Results/Results.h>

#include <string>
#include <vector>

namespace eae6320
{
	namespace Audio
	{
		class cAudioClip
		{
		public:
			static cResult Load(const std::string& i_path, cAudioClip*& o_audioClip);

			EAE6320_ASSETS_DECLAREDELETEDREFERENCECOUNTEDFUNCTIONS(cAudioClip);
			EAE6320_ASSETS_DECLAREREFERENCECOUNTINGFUNCTIONS();
			EAE6320_ASSETS_DECLAREREFERENCECOUNT();

		private:
			cResult Initialize();
			cResult CleanUp();
			
			cAudioClip() = default;
			~cAudioClip();
		
		private:
			sAudioFormat m_format;
			std::vector<uint8_t> data;

			bool m_loop = false;
			float m_volume = 1.0f;

		public:
			const sAudioFormat& GetFormat() const;
			const uint8_t* GetData() const;
			uint32_t GetDataSize() const;

			void SetLoop(bool i_loop);
			void SetVolume(float i_volume);

			bool DoesLoop() const;
			float GetVolume() const;
		};
	}
}

#endif // EAE6320_AUDIO_CLIP_H