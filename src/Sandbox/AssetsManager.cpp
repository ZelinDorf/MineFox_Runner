#include "pch.h"
#include "AssetsManager.h"

AssetManager* AssetManager::m_pInstance = nullptr;

AssetManager* AssetManager::GetInstance()
{
    if (m_pInstance == nullptr)
    {
        m_pInstance = new AssetManager();
    }

    return m_pInstance;
}

Texture* AssetManager::LoadTexture(const char* path)
{
    Texture* pTexture = new Texture(path);
    m_vTextures[path] = pTexture;

    return pTexture;
}

AssetManager::AssetManager()
{
}

Texture* AssetManager::GetTexture(const char* path)
{
    auto it = m_vTextures.find(path);

    if (it == m_vTextures.end())
        return LoadTexture(path);

    return it->second;
}