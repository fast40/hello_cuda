#include <cstdint>
#include <iostream>
// clang-format off

struct Game {
    uint64_t black_pawn_1   = 0b00000000'10000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_2   = 0b00000000'01000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_3   = 0b00000000'00100000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_4   = 0b00000000'00010000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_5   = 0b00000000'00001000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_6   = 0b00000000'00000100'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_7   = 0b00000000'00000010'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_pawn_8   = 0b00000000'00000001'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_rook_1   = 0b10000000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_rook_2   = 0b00000001'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_knight_1 = 0b01000000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_knight_2 = 0b00000010'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_bishop_1 = 0b00100000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_bishop_2 = 0b00000100'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_queen    = 0b00010000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t black_king     = 0b00001000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    uint64_t white_pawn_1   = 0b00000000'00000000'00000000'00000000'00000000'00000000'10000000'00000000;
    uint64_t white_pawn_2   = 0b00000000'00000000'00000000'00000000'00000000'00000000'01000000'00000000;
    uint64_t white_pawn_3   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00100000'00000000;
    uint64_t white_pawn_4   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00010000'00000000;
    uint64_t white_pawn_5   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00001000'00000000;
    uint64_t white_pawn_6   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000100'00000000;
    uint64_t white_pawn_7   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000010'00000000;
    uint64_t white_pawn_8   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000001'00000000;
    uint64_t white_rook_1   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'10000000;
    uint64_t white_rook_2   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00000001;
    uint64_t white_knight_1 = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'01000000;
    uint64_t white_knight_2 = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00000010;
    uint64_t white_bishop_1 = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00100000;
    uint64_t white_bishop_2 = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00000100;
    uint64_t white_queen    = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00010000;
    uint64_t white_king     = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00001000;
};
// clang-format on

const char *repr = "♟";

const char *dark_square = "\033[48;2;120;81;22m";
const char *dark_piece = "\033[30m";

const char *light_square = "\033[48;2;199;165;101m";
const char *light_piece = "\033[37m";

const char *square_color(unsigned char row, unsigned char col) {
    // top left square ((row % 2) == 0 and (col % 2) == 0) should be light.
    // 0 xor 0 = 0
    // if you move one square horizontally or vertically, you switch one of the bits.
    // 1 xor 0 = 1
    // 0 xor 1 = 1
    // if you move one square horizontally AND one square vertically, you have moved diagonally.
    // so that's the same as the 0, 0 case.
    // 1 xor 1 = 0
    // so xor = 0 should mean light and xor = 1 should mean dark

    return (row ^ col) & 1 ? dark_square : light_square;
}

const char *get_piece(Game game, unsigned char row, unsigned char col) {
    const char *pieces[] = {"♟", "♜", "♞", "♝", "♛", "♚"};
    const uint64_t target_square = (1UL << 63) >> (row * 8 + col);
    for (uint8_t i = 0; i < 32; i++) {
        printf("%lu", *reinterpret_cast<uint64_t *>(&game));
    }
    return pieces[0];
}

void print_pawn(long pawn) {
    uint64_t current_square = 1UL << 63;
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            printf("%s", (row ^ col) & 1 ? dark_square : light_square);
            printf("\033[38;2;255;255;255m");
            printf(" %s ", (pawn & current_square) ? "♟" : " ");
            printf("\033[0m");

            current_square >>= 1;
        }
        printf("\n");
    }
    printf("\n");

    return;
}

int main() {
    uint64_t black_pawn_1 = 0b00000000'00000000'00000000'00000000'00000000'00000000'01000000'00000000;
    uint64_t black_pawn_2 = 0b00000000'00000000'00000000'00000000'00000000'00000000'01000000'00000000;

    uint64_t pawn = 0b00000000'00000000'00000000'00000000'00000000'00000000'01000000'00000000;
    uint64_t moves = 0;

    moves |= (pawn << 8);                       // move up by one
    moves |= (pawn << 16) & 0x00000000FF000000; // move up by two
    moves |= (pawn << 9) & 0xFEFEFEFEFEFEFEFE;  // take left
    moves |= (pawn << 7) & 0x7F7F7F7F7F7F7F7F;  // take right

    int random_index = 1;

    char num_moves = __builtin_popcount(moves);

    print_pawn(moves);

    printf("num_moves: %d\n", num_moves);

    // we need to get the piece that was captured.
    // it could be any piece. do we have to check for all pieces?
    // loop over all pieces?
    // idk.

    // how to pick a random pawn move?
    //     well, we need to know which moves are available. if some aren't even available, we can't choose them.

    // we have 0, 1, 2, 3, or 4 valid moves.

    // idea: make everything an 8 bit thing. problem: then you need 8x clock cycles. is that true? I think so.
    // is that also true in the gpu? I'm not sure.

    // we need to know if the pawn is on the edge. then it can't capture left.

    // white and black pawns are different. this is for white pawns.

    // en pessant (taking like normal). oh but that's the other piece, not this piece. a given pawn can move 1 forward, 2 forward, and 2 diagonals.

    return 0;
}
