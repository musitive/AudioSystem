#include "./Audio.h"

void eae6320::Audio::AudioSingleton::UpdateListenerPositionAndOrientation(const Math::sVector& i_position, const Math::cQuaternion& i_orientation, const Math::sVector& i_velocity)
{
    m_listenerPosition = i_position;
    m_listenerOrientation = i_orientation;
	m_listenerVelocity = i_velocity;
}