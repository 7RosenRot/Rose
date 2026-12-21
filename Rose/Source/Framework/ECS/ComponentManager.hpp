#pragma once

#include "ComponentArray.hpp"

#include <array>
#include <cstdint>
#include <memory>
#include <typeindex>
#include <unordered_map>

namespace Rose::Framework::ECS
{

  class ComponentManager
  {
   private:
    std::unordered_map<std::type_index, COMPONENT_TYPE>          m_ComponentTypes{};
    std::array<std::unique_ptr<IComponentArray>, MAX_COMPONENTS> m_ComponentArrays{};
    COMPONENT_TYPE m_NextComponentType = 0;

    template<typename T>
    ComponentArray<T>* GetArray()
    {
      const COMPONENT_TYPE Type = GetComponentType<T>();

      if (Type >= MAX_COMPONENTS)
      {
        return nullptr;
      }

      return static_cast<ComponentArray<T>*>(m_ComponentArrays[Type].get());
    }

    template<typename T>
    const ComponentArray<T>* GetArray() const
    {
      const COMPONENT_TYPE Type = GetComponentType<T>();

      if (Type >= MAX_COMPONENTS)
      {
        return nullptr;
      }

      return static_cast<const ComponentArray<T>*>(m_ComponentArrays[Type].get());
    }

   public:
    ComponentManager() = default;
    ~ComponentManager() = default;

    ComponentManager(const ComponentManager&) = delete;
    ComponentManager& operator=(const ComponentManager&) = delete;

    template<typename T>
    void RegisterComponent()
    {
      const std::type_index Key = std::type_index(typeid(T));

      if (m_ComponentTypes.find(Key) != m_ComponentTypes.end())
      {
        // LOGGER expected

        return;
      }

      if (m_NextComponentType >= MAX_COMPONENTS)
      {
        // LOGGER expected

        return;
      }

      m_ComponentTypes.emplace(Key, m_NextComponentType);
      m_ComponentArrays[m_NextComponentType] = std::make_unique<ComponentArray<T>>();

      m_NextComponentType += 1;
    }

    template<typename T>
    COMPONENT_TYPE GetComponentType() const
    {
      const auto It = m_ComponentTypes.find(std::type_index(typeid(T)));

      if (It == m_ComponentTypes.end())
      {
        return MAX_COMPONENTS;
      }

      return It->second;
    }

    template<typename T>
    void AddComponent(_In_ ENTITY_HANDLE Handle, _In_ T Component)
    {
      ComponentArray<T>* pArray = GetArray<T>();

      if (!pArray)
      {
        // LOGGER expected

        return;
      }

      pArray->InsertComponent(Handle, std::move(Component));
    }

    template<typename T>
    void RemoveComponent(_In_ ENTITY_HANDLE Handle)
    {
      ComponentArray<T>* pArray = GetArray<T>();

      if (!pArray)
      {
        // LOGGER expected

        return;
      }

      pArray->RemoveComponent(Handle);
    }

    template<typename T>
    T& GetComponent(_In_ ENTITY_HANDLE Handle)
    {
      return GetArray<T>()->GetData(Handle);
    }

    template<typename T>
    const T& GetComponent(_In_ ENTITY_HANDLE Handle) const
    {
      return GetArray<T>()->GetData(Handle);
    }

    void EntityDestroyed(_In_ ENTITY_HANDLE Handle)
    {
      for (auto& pArray : m_ComponentArrays)
      {
        if (pArray)
        {
          pArray->EntityDestroyed(Handle);
        }
      }
    }
  };

}  // namespace Rose::Framework::ECS