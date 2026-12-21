#pragma once

#include "Handle.hpp"

#include <array>
#include <cstdint>
#include <utility>
#include <vector>

namespace Rose::Framework::ECS
{

  class IComponentArray
  {
   public:
    IComponentArray() = default;
    virtual ~IComponentArray() = default;

    virtual void EntityDestroyed(ENTITY_HANDLE Handle) = 0;
  };

  // m_ComponentArray   = {A,  B,  C,  D,  ...}
  // m_EntityRegister   = {78, 56, 91, 12, ...}
  //
  // m_Balancer [Cell]  = {...,  3, ...,  1, ..., 0, ...,  2,... }
  //            [Indx]    [..., 12, ..., 56, ..., 78, ..., 91, ...]
  // FIND BY E_IDX=12   :        ^

  template<typename T>
  class ComponentArray : public IComponentArray
  {
   private:
    std::vector<T>                          m_ComponentArray{};  // List of one-type components {A, B, C, D, ...}
    std::vector<std::uint16_t>              m_EntityRegister{};  // Map - KEY: Component Index -> RESULT: Entity Index
    std::array<std::uint16_t, MAX_ENTITIES> m_Balancer{};        // Map - KEY: Entity Index -> RESULT: Component Index

    std::uint16_t m_Size = 0;

    static void SafeMove(T& Dst, T& Src)
    {
      // Self-move protection

      if (&Dst != &Src)
      {
        Dst = std::move(Src);
      }
    }

   public:
    ComponentArray()
    {
      m_Balancer.fill(UINT16_MAX);
    }

    ComponentArray(const ComponentArray&) = delete;
    ComponentArray& operator=(const ComponentArray&) = delete;

    void InsertComponent(_In_ ENTITY_HANDLE Handle, _In_ T Component)
    {
      const std::uint16_t Index = Handle.GetIndex();
      const std::uint16_t Position = m_Size;

      m_Balancer[Index] = Position;
      m_ComponentArray.push_back(std::move(Component));
      m_EntityRegister.push_back(Index);

      m_Size += 1;
    }

    void RemoveComponent(_In_ ENTITY_HANDLE Handle)
    {
      const std::uint16_t Index = Handle.GetIndex();
      const std::uint16_t Position = m_Balancer[Index];

      SafeMove(m_ComponentArray[Position], m_ComponentArray[m_Size - 1]);
      m_EntityRegister[Position] = m_EntityRegister[m_Size - 1];

      const std::uint16_t Moved = m_EntityRegister[m_Size - 1];
      m_Balancer[Moved] = Position;

      m_ComponentArray.pop_back();
      m_EntityRegister.pop_back();
      m_Balancer[Index] = UINT16_MAX;

      m_Size -= 1;
    }

    T& GetData(_In_ ENTITY_HANDLE Handle)
    {
      const std::uint16_t Index = Handle.GetIndex();

      return m_ComponentArray[m_Balancer[Index]];
    }

    const T& GetData(_In_ ENTITY_HANDLE Handle) const
    {
      const std::uint16_t Index = Handle.GetIndex();

      return m_ComponentArray[m_Balancer[Index]];
    }

    void EntityDestroyed(_In_ ENTITY_HANDLE Handle) override
    {
      if (!Handle.IsValid())
      {
        return;
      }

      const std::uint16_t Index = Handle.GetIndex();
      if (m_Balancer[Index] != UINT16_MAX)
      {
        RemoveComponent(Handle);
      }
    }
  };
} //  Rose::Framework::ECS
