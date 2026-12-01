#include "../Audio.h"
#include "ExternalLibraries.win.h"

#include <Engine/Logging/Logging.h>
#include <Engine/Math/cMatrix_transformation.h>

// https://www.audio-digital.net/x-pages/xaudio-tutorial.html

eae6320::cResult eae6320::Audio::AudioSingleton::Initialize()
{
	auto result = Results::Success;
	HRESULT hr;

	// Initialize the listener's position and orientation
	m_listenerPosition = eae6320::Math::sVector(0.0f, 0.0f, 0.0f);
	m_listenerVelocity = eae6320::Math::sVector(0.0f, 0.0f, 0.0f);
	m_listenerOrientation = eae6320::Math::cQuaternion();

	// Apparently this is not needed on recent versions of XAudio2
	hr = ::CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	if (FAILED(hr)) return Results::Failure;

	// Initialize XAudio2
	hr = ::XAudio2Create(&xAudio2, 0, XAUDIO2_DEFAULT_PROCESSOR);
	if (FAILED(hr)) return Results::Failure;

	// Create the mastering voice
	hr = xAudio2->CreateMasteringVoice(&xAudio2MasteringVoice);
	if (FAILED(hr)) return Results::Failure;

	// Get the channel mask of the mastering voice
	DWORD channelMask;
	hr = xAudio2MasteringVoice->GetChannelMask(&channelMask);
	if (FAILED(hr)) return Results::Failure;

	// Initialize the 3D audio system
	hr = X3DAudioInitialize(channelMask, X3DAUDIO_SPEED_OF_SOUND, x3DAudio);
	if (FAILED(hr)) return Results::Failure;

	return result;
}

eae6320::cResult eae6320::Audio::AudioSingleton::CleanUp()
{
	auto result = Results::Success;

	if (xAudio2MasteringVoice)
	{
		xAudio2MasteringVoice->DestroyVoice();
		xAudio2MasteringVoice = nullptr;
	}

	if (xAudio2)
	{
		xAudio2->Release();
		xAudio2 = nullptr;
	}

	return result;
}

X3DAUDIO_LISTENER eae6320::Audio::AudioSingleton::BuildX3DAudioListener() const
{
	// Gather the necessary data
	eae6320::Math::cMatrix_transformation listenerTransform(m_listenerOrientation, m_listenerPosition);
	eae6320::Math::sVector listenerForward = m_listenerOrientation.CalculateForwardDirection();
	eae6320::Math::sVector listenerUp = listenerTransform.GetUpDirection();

	// Build the X3DAudio Listener
	X3DAUDIO_LISTENER listener = {};
	listener.Position = { m_listenerPosition.x, m_listenerPosition.y, -m_listenerPosition.z };
	listener.Velocity = { m_listenerVelocity.x, m_listenerVelocity.y, -m_listenerVelocity.z };
	listener.OrientFront = { listenerForward.x, listenerForward.y, -listenerForward.z };
	listener.OrientTop = { listenerUp.x, listenerUp.y, -listenerUp.z };

	return listener;
}

eae6320::cResult eae6320::Audio::AudioSingleton::CreateSourceVoice(IXAudio2SourceVoice** o_sourceVoice, WAVEFORMATEX* i_waveFormat)
{
	auto result = Results::Success;

	HRESULT hr = xAudio2->CreateSourceVoice(o_sourceVoice, i_waveFormat);
	if (FAILED(hr)) return Results::Failure;

	return result;
}

UINT32 eae6320::Audio::AudioSingleton::GetChannelCount() const
{
	XAUDIO2_VOICE_DETAILS masteringVoiceDetails;
	xAudio2MasteringVoice->GetVoiceDetails(&masteringVoiceDetails);
	return masteringVoiceDetails.InputChannels;
}

WAVEFORMATEX eae6320::Audio::ConvertAudioFormatToWaveFormatEx(const sAudioFormat& i_audioFormat)
{
	WAVEFORMATEX waveFormat{};
	waveFormat.wFormatTag = i_audioFormat.encoding;
	waveFormat.nChannels = i_audioFormat.channels;
	waveFormat.nSamplesPerSec = i_audioFormat.sampleRate;
	waveFormat.nAvgBytesPerSec = i_audioFormat.bytesPerSecond;
	waveFormat.nBlockAlign = i_audioFormat.blockAlign;
	waveFormat.wBitsPerSample = i_audioFormat.bitsPerSample;
	return waveFormat;
}