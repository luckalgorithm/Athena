#pragma once

#include "bitboard.h"
#include "chess.h"
#include "color.h"
#include "constants.h"
#include <cstdint>

namespace athena
{

struct alignas(CACHELINE_SIZE) Straight
{
    Bitboard vertical;
    Bitboard horizontal;
};

struct alignas(CACHELINE_SIZE) Diagonal
{
    Bitboard diag;
    Bitboard anti;
};

struct alignas(CACHELINE_SIZE) Adjacent
{
    Bitboard king;
    Bitboard knight;
};

extern const std::array<Straight, SQUARE_NB> STRAIGHT;
extern const std::array<Diagonal, SQUARE_NB> DIAGONAL;
extern const std::array<Adjacent, SQUARE_NB> ADJACENT;



extern const std::array<std::array<std::pair<Bitboard, Bitboard>, ALLIANCE_NB>, SQUARE_NB> PRECOMPUTED_PAWN_ATTACKS;

alignas(64) 
extern const std::array<std::array<Bitboard, COLOR_NB>, SQUARE_NB> PRECOMPUTED_PAWN_ATTACKS_2;

inline auto get_pawn_attacks(Square sq, Color color) noexcept {
    auto reorder = 
        ((color.value_ & 0b01) << 1) | 
        ((color.value_ & 0b10) >> 1);
    return PRECOMPUTED_PAWN_ATTACKS_2[static_cast<uint8_t>(sq)][reorder];
}

// vertical
// horizontal

// Bishop PEXT tables
extern const std::array<std::array<uint64_t, 1024>, SQUARE_NB> PEXT_TABLE_DIAG;
extern const std::array<std::array<uint64_t, 1024>, SQUARE_NB> PEXT_TABLE_ANTI;

inline Bitboard bishop_attacks(Square sq, const Bitboard& occupied) noexcept
{
    auto [diag, anti] = DIAGONAL[static_cast<uint8_t>(sq)];

    Bitboard bb1(occupied & diag);
    Bitboard bb2(occupied & anti);

    uint64_t mask1 = PEXT_TABLE_DIAG[static_cast<uint8_t>(sq)][extract_bits(bb1.combine(), diag.combine())];
    uint64_t mask2 = PEXT_TABLE_ANTI[static_cast<uint8_t>(sq)][extract_bits(bb2.combine(), anti.combine())];

    return (diag & mask1) | (anti & mask2);
}

// Rook PEXT tables
extern const std::array<std::array<Bitboard, 4096>, RANK_NB    > PEXT_TABLE_VERTICAL; // reduce size
extern const std::array<std::array<uint64_t, 4096>, CHUNK_SIZE > PEXT_TABLE_HORIZONTAL;

extern const std::array<Bitboard, FILE_NB - 2> VERTICAL_MASK_TABLE;

// pair.first  = file mask
// pair.second = rank mask
extern const std::array<std::pair<Bitboard, Bitboard>, SQUARE_NB - 40> STONE_MASK_TABLE;

inline constexpr std::pair<Bitboard, Bitboard> stone_mask(Square sq) noexcept {
    return STONE_MASK_TABLE[sq.value_ - 20];
}

inline Bitboard rook_attacks(Square sq, const Bitboard& occupied) noexcept
{
    Bitboard attacks(0, 0, 0, 0);

    const auto f = sq.file();
    const auto r = sq.rank();

    uint32_t occupied_files = 0;
    for (std::size_t chunk = 0; chunk < CHUNK_NB; ++chunk)
    {
        const uint64_t shifted = occupied.chunks_[chunk] << (15 - f);
        for (std::size_t byte = 0; byte < 8; ++byte)
        {
            occupied_files |=
                ((shifted >> (byte * 8 + 7)) & 1ULL)
                << (chunk * 8 + byte);
        }
    }

    Bitboard vertical =
        PEXT_TABLE_VERTICAL[r][extract_bits(occupied_files, 0x0AAAAAA0U)];
    vertical << f;
    attacks |= vertical;

    const auto chunk = sq.chunk();
    const auto shift = (r & 0b11) * FILE_NB;
    const auto occ = occupied.chunks_[chunk] >> shift;

    const auto upper = occ & (0xFFFFULL << (1 + f));
    const auto lower = occ & (0xFFFFULL >> (16 - f));
    const auto nearest_lower =
        0x8000000000000000ULL >> std::countl_zero(lower | 1);
    const auto diff = upper ^ (upper - nearest_lower);

    attacks.chunks_[chunk] |=
        (diff & (0x7FFEULL ^ (1 << f))) << shift;

    return attacks & valid_bitboard();
}

inline Bitboard bishop_attacks(Square sq) noexcept
{
    return 
    DIAGONAL[static_cast<uint8_t>(sq)].diag | 
    DIAGONAL[static_cast<uint8_t>(sq)].anti;
}

inline Bitboard rook_attacks(Square sq) noexcept
{
    return 
    STRAIGHT[static_cast<uint8_t>(sq)].vertical | 
    STRAIGHT[static_cast<uint8_t>(sq)].horizontal;
}

inline Adjacent crawl_attacks(Square sq) noexcept
{
    return ADJACENT[static_cast<uint8_t>(sq)];
}

template<Team team>
inline std::pair<Bitboard, Bitboard> pawn_attacks(Square sq) noexcept {
    return PRECOMPUTED_PAWN_ATTACKS[static_cast<uint8_t>(sq)][static_cast<uint8_t>(team)];
}

// ===== between mask (template specialization) ===== //

template<Piece piece>
inline Bitboard compute_between_mask(Square sq1, Square sq2) noexcept;

template<>
inline Bitboard compute_between_mask<Piece::Bishop>(Square sq1, Square sq2) noexcept
{
    return 
    bishop_attacks(sq1) & 
    bishop_attacks(sq2) & subtract(sq1, sq2);
}

template<>
inline Bitboard compute_between_mask<Piece::Rook>(Square sq1, Square sq2) noexcept
{
    return 
    rook_attacks(sq1) & 
    rook_attacks(sq2) & subtract(sq1, sq2);
}

} // namespace athena
