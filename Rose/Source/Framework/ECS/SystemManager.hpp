#pragma once

#include "Handle.hpp"

#include <cstdint>
#include <memory>
#include <set>
#include <typeindex>
#include <unordered_map>

namespace Rose::Framework::ECS
{

  class Coordinator;
  class SystemManager;

  class System
  {
    friend class SystemManager;
    friend class Coordinator;

   protected:
    std::set<ENTITY_HANDLE> m_Entities{};
    Coordinator* m_pCoordinator = nullptr;

   public:
    virtual ~System() = default;

    const std::set<ENTITY_HANDLE>& GetEntities() const noexcept { return m_Entities; }
    std::size_t GetEntityCount() const noexcept { return m_Entities.size(); }
  };

  class SystemManager
  {
   private:
    struct SystemEntry
    {
      SIGNATURE               Signature{};
      std::shared_ptr<System> pSystem{};
      bool                    HasSignature = false;
    };

    std::unordered_map<std::type_index, SystemEntry> m_Systems{};

   public:
    SystemManager() = default;
    ~SystemManager() = default;

    SystemManager(const SystemManager&) = delete;
    SystemManager& operator=(const SystemManager&) = delete;

    template<typename T>
    std::shared_ptr<T> RegisterSystem()
    {
      const std::type_index Key = std::type_index(typeid(T));

      if (m_Systems.find(Key) != m_Systems.end())
      {
        // LOGGER expected

        return nullptr;
      }

      auto pSystem = std::make_shared<T>();

      m_Systems.emplace(Key, SystemEntry{ SIGNATURE{}, pSystem, false });

      return pSystem;
    }

    template<typename T>
    void SetSignature(_In_ SIGNATURE Signature)
    {
      const std::type_index Key = std::type_index(typeid(T));
      const auto It = m_Systems.find(Key);

      if (It == m_Systems.end())
      {
        // LOGGER expected

        return;
      }

      It->second.Signature = Signature;
      It->second.HasSignature = true;
    }

    void EntityDestroyed(_In_ ENTITY_HANDLE Handle)
    {
      for (auto& [Type, Entry] : m_Systems)
      {
        Entry.pSystem->m_Entities.erase(Handle);
      }
    }

    void EntitySignatureChanged(_In_ ENTITY_HANDLE Handle, _In_ SIGNATURE Signature)
    {
      for (auto& [Type, Entry] : m_Systems)
      {
        if (!Entry.HasSignature)
        {
          continue;
        }

        if ((Signature & Entry.Signature) == Entry.Signature)
        {
          Entry.pSystem->m_Entities.insert(Handle);
        }
        else
        {
          Entry.pSystem->m_Entities.erase(Handle);
        }
      }
    }
  };

}  // namespace Rose::Framework::ECS