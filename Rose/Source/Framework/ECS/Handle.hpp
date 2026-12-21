#pragma once

#include <cstdint>
#include <bitset>

namespace Rose::Framework::ECS
{

  struct ENTITY_HANDLE 
  {
   private:
    static constexpr std::uint8_t INDEX_BITS = 16U;
    static constexpr std::uint8_t STAGE_BITS = 16U;

    static constexpr std::uint32_t INDEX_MAX = UINT16_MAX;
    static constexpr std::uint32_t STAGE_MAX = UINT16_MAX;

    static constexpr std::uint32_t INDEX_MASK = INDEX_MAX << STAGE_BITS;
    static constexpr std::uint32_t STAGE_MASK = STAGE_MAX;

    std::uint32_t ID = INDEX_MASK;

    //
    //                         STAGE    MAX: 65536
    //                         ↓                 ↓
    //   0x0000.0000.0000.0000.0000.0000.0000.0000
    //     ↑                 ↑
    //     INDEX    MAX: 65536

   public:
    ENTITY_HANDLE() = default;

    ENTITY_HANDLE(
      _In_ std::uint32_t Index,
      _In_ std::uint32_t Stage
    ) {
      SetIndex(Index);

      SetStage(Stage);
    }

    inline bool IsValid() const noexcept
    {
      return GetIndex() != INDEX_MAX;
    }

    inline std::uint16_t GetIndex() const noexcept
    {
      return static_cast<std::uint16_t>((ID & INDEX_MASK) >> STAGE_BITS);
    }

    inline std::uint16_t GetStage() const noexcept
    {
      return static_cast<std::uint16_t>(ID & STAGE_MASK);
    }

    inline void SetIndex(_In_ std::uint32_t Index) noexcept
    {
      if (Index > INDEX_MAX)
      {
        // LOGGER expected

        Invalidate();

        return;
      }
      
      ID = (Index << STAGE_BITS) | (ID & STAGE_MASK);
    }

    inline void SetStage(_In_ std::uint32_t Stage) noexcept
    {
      if (Stage > STAGE_MAX)
      {
        // LOGGER expected

        Invalidate();

        return;
      }

      ID = (ID & INDEX_MASK) | Stage;
    }

    inline void Invalidate() noexcept
    {
      SetIndex(INDEX_MAX);
    }

    inline void UpStage() noexcept
    {
      std::uint16_t Stage = static_cast<std::uint16_t>(ID & STAGE_MASK);

      SetStage(Stage + 1U);
    }

    bool operator==(_In_ const ENTITY_HANDLE& Other) const noexcept
    {
      return ID == Other.ID;
    }

    bool operator!=(_In_ const ENTITY_HANDLE& Other) const noexcept
    {
      return ID != Other.ID;
    }

    bool operator<(_In_ const ENTITY_HANDLE& Other) const noexcept
    {
      return ID < Other.ID;
    }
  };

  constexpr std::uint16_t MAX_ENTITIES   = 0xFFFFU;
  constexpr std::uint8_t  MAX_COMPONENTS = 64U;
  
  using COMPONENT_TYPE = std::uint8_t;
  using SIGNATURE      = std::bitset<MAX_COMPONENTS>;
}