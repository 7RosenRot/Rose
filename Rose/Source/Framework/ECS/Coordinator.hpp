#pragma once

#include "ComponentManager.hpp"
#include "EntityManager.hpp"
#include "SystemManager.hpp"

#include <memory>

namespace Rose::Framework::ECS
{

  class Coordinator
  {
   private:
    std::unique_ptr<ComponentManager> m_pComponentManager{};
    std::unique_ptr<EntityManager>    m_pEntityManager{};
    std::unique_ptr<SystemManager>    m_pSystemManager{};

   public:
    Coordinator()
    {
      m_pComponentManager = std::make_unique<ComponentManager>();
      m_pEntityManager    = std::make_unique<EntityManager>();
      m_pSystemManager    = std::make_unique<SystemManager>();
    }

    ~Coordinator() = default;

    Coordinator(const Coordinator&) = delete;
    Coordinator& operator=(const Coordinator&) = delete;

    // --- Entity ---

    ENTITY_HANDLE CreateEntity()
    {
      return m_pEntityManager->CreateEntity();
    }

    void DestroyEntity(_In_ ENTITY_HANDLE Handle)
    {
      if (!m_pEntityManager->IsAlive(Handle))
      {
        // LOGGER expected

        return;
      }

      m_pEntityManager->DestroyEntity(Handle);
      m_pComponentManager->EntityDestroyed(Handle);
      m_pSystemManager->EntityDestroyed(Handle);
    }

    bool IsAlive(_In_ ENTITY_HANDLE Handle) const noexcept
    {
      return m_pEntityManager->IsAlive(Handle);
    }

    // --- Component ---

    template<typename T>
    void RegisterComponent()
    {
      m_pComponentManager->RegisterComponent<T>();
    }

    template<typename T>
    void AddComponent(_In_ ENTITY_HANDLE Handle, _In_ T Component)
    {
      if (!m_pEntityManager->IsAlive(Handle))
      {
        // LOGGER expected

        return;
      }

      const COMPONENT_TYPE Type = m_pComponentManager->GetComponentType<T>();

      if (Type >= MAX_COMPONENTS)
      {
        // LOGGER expected

        return;
      }

      m_pComponentManager->AddComponent<T>(Handle, std::move(Component));

      SIGNATURE Signature = m_pEntityManager->GetSignature(Handle);
      Signature.set(Type, true);
      m_pEntityManager->SetSignature(Handle, Signature);

      m_pSystemManager->EntitySignatureChanged(Handle, Signature);
    }

    template<typename T>
    void RemoveComponent(_In_ ENTITY_HANDLE Handle)
    {
      if (!m_pEntityManager->IsAlive(Handle))
      {
        // LOGGER expected

        return;
      }

      const COMPONENT_TYPE Type = m_pComponentManager->GetComponentType<T>();

      if (Type >= MAX_COMPONENTS)
      {
        // LOGGER expected

        return;
      }

      m_pComponentManager->RemoveComponent<T>(Handle);

      SIGNATURE Signature = m_pEntityManager->GetSignature(Handle);
      Signature.set(Type, false);
      m_pEntityManager->SetSignature(Handle, Signature);

      m_pSystemManager->EntitySignatureChanged(Handle, Signature);
    }

    template<typename T>
    T& GetComponent(_In_ ENTITY_HANDLE Handle)
    {
      return m_pComponentManager->GetComponent<T>(Handle);
    }

    template<typename T>
    const T& GetComponent(_In_ ENTITY_HANDLE Handle) const
    {
      return m_pComponentManager->GetComponent<T>(Handle);
    }

    template<typename T>
    COMPONENT_TYPE GetComponentType() const
    {
      return m_pComponentManager->GetComponentType<T>();
    }

    // --- System ---

    template<typename T>
    std::shared_ptr<T> RegisterSystem()
    {
      auto pSystem = m_pSystemManager->RegisterSystem<T>();

      if (pSystem)
      {
        pSystem->m_pCoordinator = this;
      }

      return pSystem;
    }

    template<typename T>
    void SetSystemSignature(_In_ SIGNATURE Signature)
    {
      m_pSystemManager->SetSignature<T>(Signature);
    }
  };

}  // namespace Rose::Framework::ECS