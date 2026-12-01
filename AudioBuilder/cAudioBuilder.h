/*
	This class builds audio banks from Lua configuration files
*/

#ifndef EAE6320_AUDIO_BUILDER_H
#define EAE6320_AUDIO_BUILDER_H

// Includes
//=========

#include <Tools/AssetBuildLibrary/iBuilder.h>

// Class Declaration
//==================

namespace eae6320
{
	namespace Assets
	{
		class cAudioBuilder final : public iBuilder
		{
			// Inherited Implementation
			//=========================

		private:
			cResult Build( const std::vector<std::string>& i_arguments ) final;
		};
	}
}

#endif	// EAE6320_AUDIO_BUILDER_H
