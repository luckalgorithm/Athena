#include <gtest/gtest.h>
#include <algorithm>
#include <numeric>
#include <string>
#include "constants.h"
#include "fen.h"
#include "perft.h"
#include "position.h"

using namespace athena;

TEST(PerftTest, Modern) {
    Position pos;
    pos.init(STARTPOS);

    Perft perft;
    Perft::Options opt{};

    EXPECT_EQ(perft.perft(pos, 1, GameSetup::Modern), 20ULL);
    EXPECT_EQ(perft.perft(pos, 2, GameSetup::Modern), 395ULL);
    EXPECT_EQ(perft.perft(pos, 3, GameSetup::Modern), 7800ULL);
    EXPECT_EQ(perft.perft(pos, 4, GameSetup::Modern), 152050ULL);
}

TEST(PerftTest, MixedNoisyAndQuietMoves) {
    Position pos;
    pos.init(
        "R-0,0,0,0-1,0,1,1-1,1,1,1-0,0,0,0-0-"
        "x,x,x,yR,1,yB,yK,3,yR,x,x,x/"
        "x,x,x,yP,yP,yP,yP,2,yP,yP,x,x,x/"
        "x,x,x,yN,4,yP,1,yN,x,x,x/"
        "bR,bP,5,yP,2,gP,2,gR/"
        "bN,bP,10,gP,1/"
        "bB,10,gN,gP,1/"
        "1,bP,9,gP,1,gK/"
        "bK,1,bP,9,gP,1/"
        "yQ,bP,bP,8,gP,2/"
        "7,bQ,2,gP,2,gN/"
        "1,bP,10,gP,gR/"
        "x,x,x,4,rP,3,x,x,x/"
        "x,x,x,rP,rP,rP,2,rP,gB,rP,x,x,x/"
        "x,x,x,rR,1,rB,1,rK,rB,rN,rR,x,x,x");

    Perft perft;
    EXPECT_EQ(perft.perft(pos, 1, GameSetup::Modern), 26ULL);
}

TEST(PerftTest, DivideMatchesPerft) {
    Position pos;
    pos.init(STARTPOS);

    Perft perft;
    const auto results =
        perft.divide(pos, 2, GameSetup::Modern);
    const auto nodes = std::accumulate(
        results.begin(), results.end(), uint64_t{0},
        [](uint64_t total, const PerftResult& result) {
            return total + result.nodes;
        });

    EXPECT_EQ(results.size(), 20ULL);
    EXPECT_EQ(nodes, perft.perft(pos, 2, GameSetup::Modern));
}

TEST(PerftTest, FiltersMovesThatLeaveRoyalInCheck) {
    Position pos;
    pos.init(STARTPOS);

    Perft perft;
    const auto root = perft.divide(pos, 1, GameSetup::Modern);

    const auto inspect_move = [&](const std::string& uci) {
        const auto result = std::find_if(
            root.begin(), root.end(),
            [&](const PerftResult& entry) {
                return entry.move.uci(true) == uci;
            });

        ASSERT_NE(result, root.end());

        pos.makemove(result->move, GameSetup::Modern);
        EXPECT_EQ(perft.perft(pos, 1, GameSetup::Modern), 18ULL);
        pos.undomove(result->move, GameSetup::Modern);
    };

    inspect_move("g3g4");
    inspect_move("g3g5");
}

// From Terminator
// ply=1, positions=20
// ply=2, positions=395
// ply=3, positions=7800
// ply=4, positions=152050
// ply=5, positions=3452310
// ply=6, positions=77430383
// ply=7, positions=1735784286
