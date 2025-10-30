#include "pch.h"
#include "PhysicManager.h"

#include "Collider.h"

bool PhysicManager::CanCollideWith(Collider* collider1, Collider* collider2)
{
	for (int type : collider1->m_vNoCollideWith)
	{
		if (type == collider2->GetType())
		{
			return false;
		}
	}

	for (int type : collider2->m_vNoCollideWith)
	{
		if (type == collider1->GetType())
		{
			return false;
		}
	}

	return true;
}

void PhysicManager::CheckCollision(std::vector<Collider*> collider)
{
	for (int i = 0; i < collider.size(); i++)
	{
		for (int j = i + 1; j < collider.size(); j++)
		{
			if (collider[i] == collider[j])
				continue;

			if (CanCollideWith(collider[i], collider[j]) == false)
				continue;


			gce::Vector3f32 pos1 = collider[i]->GetPositionWithOffset();
			gce::Vector3f32 pos2 = collider[j]->GetPositionWithOffset();

			gce::Vector3f32 dir = pos2 - pos1;
			float dist = sqrt((pos1.x - pos2.x) * (pos1.x - pos2.x) + (pos1.y - pos2.y) * (pos1.y - pos2.y) + (pos1.z - pos2.z) * (pos1.z - pos2.z));
			float minDist = collider[i]->GetRayon() + collider[j]->GetRayon();

			if (dist <= minDist)
			{
				collider[i]->OnCollision(collider[j]);
				collider[j]->OnCollision(collider[i]);

				float overlap = 0.5f * (minDist - dist);
				dir = dir / dist;

				pos1 -= dir * overlap;
				pos2 += dir * overlap;

				if (collider[i]->IsStatic() == false)
					collider[i]->SetPosition(pos1);

				if (collider[j]->IsStatic() == false)
					collider[j]->SetPosition(pos2);

				//rebond
				if (collider[i]->IsBounce() || collider[j]->IsBounce())
				{
					float restitution = 0.8f;

					gce::Vector3f32 v1 = *collider[i]->GetVelocity();
					gce::Vector3f32 v2 = *collider[j]->GetVelocity();

					gce::Vector3f32 rv = v2 - v1;

					float temp = rv.x * dir.x + rv.y * dir.y + rv.z * dir.z;

					float cImpulse = -(1 + restitution) * temp / 2.0f;
					gce::Vector3f32 impulse = dir * cImpulse;

					if (collider[i]->IsBounce())
						*collider[i]->GetVelocity() -= impulse;

					if (collider[j]->IsBounce())
						*collider[j]->GetVelocity() -= impulse;
				}
			}
		}
	}
}
