#include "pch.h"
#include "RunnerCamera.h"
#include "Character.h"

RunnerCamera::RunnerCamera()
{
	m_pCamera = new Camera(CameraType::PERSPECTIVE);
    m_pCamera->SetRotation({ 0.0f, 0.0f, 0.0f });
    m_pCamera->SetFOV(gce::PI / 4.0f);
    m_pCamera->SetFarPlane(500.0f);
    m_pCamera->SetNearPlane(0.001f);

}

void RunnerCamera::UpdatePos()
{
    gce::Vector3f32 newPos = m_pPlayer->GetGeo()->GetPosition() + mPosFromPlayer;

    m_pCamera->SetPosition(newPos);
}