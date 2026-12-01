#include "../Audio.h"
#include "../cAudioPlayer3D.h"
#include "ExternalLibraries.win.h"

#include <Engine/Math/cMatrix_transformation.h>
#include <Engine/Logging/Logging.h>
#include <Engine/ScopeGuard/cScopeGuard.h>

#include <new>
#include <vector>

eae6320::cResult eae6320::Audio::cAudioPlayer3D::Create(cAudioPlayer3D*& o_audioPlayer3D, cAudioClip* i_clip)
{
	o_audioPlayer3D = nullptr;

	auto result = Results::Success;
	auto* player = new (std::nothrow) cAudioPlayer3D();

	if (!player)
	{
		Logging::OutputError("Failed to allocate 3D audio player");
		return Results::OutOfMemory;
	}

	cScopeGuard scopeGuard([&]()
	{
		if (result)
		{
			o_audioPlayer3D = player;
		}
		else
		{
			player->DecrementReferenceCount();
		}
	});

	player->m_buffer.pAudioData = i_clip->GetData();
	player->m_buffer.AudioBytes = static_cast<UINT32>(i_clip->GetDataSize());
	player->m_buffer.Flags = XAUDIO2_END_OF_STREAM;

	eae6320::Audio::sAudioFormat format = i_clip->GetFormat();
	WAVEFORMATEX waveFormat = eae6320::Audio::ConvertAudioFormatToWaveFormatEx(format);

	auto& audioSingleton = eae6320::Audio::AudioSingleton::GetInstance();
	if (!(result = audioSingleton.CreateSourceVoice(&player->m_sourceVoice, reinterpret_cast<WAVEFORMATEX*>(&waveFormat))))
	{
		return result;
	}

	i_clip->IncrementReferenceCount();
	player->m_clip = i_clip;

	return result;
	}

void eae6320::Audio::cAudioPlayer3D::SetPositionAndOrientation(const Math::sVector& i_position, const Math::cQuaternion& i_orientation, const Math::sVector& i_velocity)
{
	m_position = i_position;
	m_orientation = i_orientation;
	m_velocity = i_velocity;
}

void eae6320::Audio::cAudioPlayer3D::Update(const float i_elapsedSecondCount_sinceLastUpdate)
{
	eae6320::Audio::AudioSingleton& audioSingleton = eae6320::Audio::AudioSingleton::GetInstance();

	const UINT32 sourceChannels = GetChannelCount();
	const UINT32 destinationChannels = audioSingleton.GetChannelCount();

	X3DAUDIO_LISTENER listener = audioSingleton.BuildX3DAudioListener();
	X3DAUDIO_EMITTER emitter = BuildX3DAudioEmitter();

	float stereoAzimuths[] = {
		3.0f * X3DAUDIO_PI / 2.0f,
		X3DAUDIO_PI / 2.0f
	};

	emitter.ChannelCount = sourceChannels;
	emitter.ChannelRadius = m_audio3DSettings.channelRadius;
	emitter.pChannelAzimuths = (sourceChannels == 2 ? stereoAzimuths : nullptr);

	emitter.CurveDistanceScaler = m_audio3DSettings.curveDistanceScaler;
	emitter.DopplerScaler = m_audio3DSettings.dopplerScaler;

	std::vector<float> matrix(sourceChannels * destinationChannels);

	X3DAUDIO_DSP_SETTINGS dsp{};
	dsp.SrcChannelCount = sourceChannels;
	dsp.DstChannelCount = destinationChannels;
	dsp.pMatrixCoefficients = matrix.data();

	constexpr UINT32 calculateMatrixAndDoppler = X3DAUDIO_CALCULATE_MATRIX | X3DAUDIO_CALCULATE_DOPPLER;
	X3DAudioCalculate(audioSingleton.x3DAudio, &listener, &emitter, calculateMatrixAndDoppler, &dsp);

	m_sourceVoice->SetOutputMatrix(audioSingleton.xAudio2MasteringVoice, sourceChannels, destinationChannels, matrix.data());
	const HRESULT frequencyRatioResult = m_sourceVoice->SetFrequencyRatio(dsp.DopplerFactor);
	if (FAILED(frequencyRatioResult))
	{
		Logging::OutputError("Failed to set 3D audio Doppler frequency ratio");
	}
}

X3DAUDIO_EMITTER eae6320::Audio::cAudioPlayer3D::BuildX3DAudioEmitter() const
{
	// Gather the necessary data
	eae6320::Math::cMatrix_transformation worldTransform(m_orientation, m_position);
	eae6320::Math::sVector forward = m_orientation.CalculateForwardDirection();
	eae6320::Math::sVector up = worldTransform.GetUpDirection();

	// Build the X3DAudio Emitter
	X3DAUDIO_EMITTER emitter = {};
	emitter.Position = { m_position.x, m_position.y, -m_position.z };
	emitter.Velocity = { m_velocity.x, m_velocity.y, -m_velocity.z };
	emitter.OrientFront = { forward.x, forward.y, -forward.z };
	emitter.OrientTop = { up.x, up.y, -up.z };

	return emitter;
}

eae6320::Audio::sAudio3DSettings eae6320::Audio::cAudioPlayer3D::GetAudio3DSettings() const
{
	return m_audio3DSettings;
}

void eae6320::Audio::cAudioPlayer3D::SetAudio3DSettings(const eae6320::Audio::sAudio3DSettings& i_audio3DSettings)
{
	m_audio3DSettings = i_audio3DSettings;
}