#pragma once

#include "Handle.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace Rose::Framework::ECS
{

  class EntityManager
  {
   private:
    std::array<ENTITY_HANDLE, MAX_ENTITIES> m_Entities{};
    std::array<SIGNATURE, MAX_ENTITIES> m_Signatures{};
    std::vector<std::uint16_t> m_FreeIndices{};
    std::uint16_t m_EntitiesAlive = 0;

   public:
    EntityManager()
    {
      m_FreeIndices.reserve(MAX_ENTITIES);
      
      for (std::uint16_t Entity = 0; Entity < MAX_ENTITIES; Entity += 1)
      {
        m_FreeIndices.push_back(Entity);
      }
    }

    EntityManager(_In_ const EntityManager&) = delete;
    EntityManager& operator=(const EntityManager&) = delete;

    bool IsAlive(ENTITY_HANDLE Handle) const noexcept
    {
      return (Handle.IsValid()) && (m_Entities[Handle.GetIndex()] == Handle);
    }

    bool IsOverflow() const noexcept
    {
      return m_FreeIndices.empty();
    }

    std::uint32_t GetEntitiesAlive() const noexcept
    {
      return m_EntitiesAlive;
    }

    ENTITY_HANDLE CreateEntity()
    {
      if (IsOverflow())
      {
        // LOGGER expected

        return ENTITY_HANDLE{};
      }

      const std::uint16_t Index = m_FreeIndices.back();
      m_FreeIndices.pop_back();

      const std::uint16_t Stage = m_Entities[Index].GetStage();

      const ENTITY_HANDLE Handle(Index, Stage);

      m_Entities[Index] = Handle;
      m_Signatures[Index].reset();

      m_EntitiesAlive += 1;

      return Handle;
    }

    void DestroyEntity(_In_ ENTITY_HANDLE Handle)
    {
      if (!IsAlive(Handle))
      {
        // LOGGER expected

        return;
      }

      const std::uint16_t Index = Handle.GetIndex();

      m_Signatures[Index].reset();

      m_Entities[Index].UpStage();

      if (m_Entities[Index].IsValid())
      {
        m_Entities[Index].Invalidate();

        m_FreeIndices.push_back(Index);
      }

      m_EntitiesAlive -= 1;
    }

    void SetSignature(_In_ ENTITY_HANDLE Handle, _In_ SIGNATURE Signature)
    {
      if (!IsAlive(Handle))
      {
        // LOGGER expected

        return;
      }

      m_Signatures[Handle.GetIndex()] = Signature;
    }

    SIGNATURE GetSignature(_In_ ENTITY_HANDLE Handle) const
    {
      if (!IsAlive(Handle))
      {
        // LOGGER expected

        return SIGNATURE{};
      }

      return m_Signatures[Handle.GetIndex()];
    }
  };

}  // namespace Rose::Framework::ECS