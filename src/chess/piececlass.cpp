#include "piececlass.h"

namespace athena
{

PieceClass::PieceClass(std::string_view piece_class) noexcept
{
    Color color(piece_class.substr(0, 1));
    Piece piece(piece_class.substr(1, 1));
    encoded_ = (static_cast<uint8_t>(color) << 3) |
               static_cast<uint8_t>(piece);
}

std::string PieceClass::uci() const noexcept
{
    return color().uci() + piece().uci();
}

} // namespace athena
