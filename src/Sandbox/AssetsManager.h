#pragma once
#include <iostream>

class AssetManager
{
private:
	static AssetManager* m_pInstance;

	std::map<const char*, Texture*> m_vTextures;

	Texture* LoadTexture(const char* path);

public:
	static AssetManager* GetInstance();

	AssetManager();

	Texture* GetTexture(const char* path);

};
