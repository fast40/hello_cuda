#include <chrono>
#include <cstdio>

/*
   How many distinct piece types are there in chess?
   1. pawn
   2. rook
   3. knight
   4. bishop
   5. queen
   6. king

   2 colors. so that's 6 * 2 = 12 different bitboards.
   each bitboard is 64 bits (64 squares) = 8 bytes.
   12 * 8 = 96 bytes per game.

   let's start with like 1024 games.
*/

#define N 1024

// clang-format off
struct ChessGame {
    long black_pawn   = 0b00000000'11111111'00000000'00000000'00000000'00000000'00000000'00000000;
    long black_rook   = 0b10000001'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    long black_knight = 0b01000010'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    long black_bishop = 0b00100100'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    long black_queen  = 0b00010000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    long black_king   = 0b00001000'00000000'00000000'00000000'00000000'00000000'00000000'00000000;
    long white_pawn   = 0b00000000'00000000'00000000'00000000'00000000'00000000'11111111'00000000;
    long white_rook   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'10000001;
    long white_knight = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'01000010;
    long white_bishop = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00100100;
    long white_queen  = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00010000;
    long white_king   = 0b00000000'00000000'00000000'00000000'00000000'00000000'00000000'00001000;
};
// clang-format on

void print_game(const ChessGame &game) {
    // Piece Unicode characters (black set for both — filled glyphs)
    const char *pieces[] = {
        "♟", "♜", "♞", "♝", "♛", "♚", // black pieces
        "♟", "♜", "♞", "♝", "♛", "♚"  // white pieces (same glyph, different color)
    };
    const long *boards[] = {&game.black_pawn, &game.black_rook, &game.black_knight, &game.black_bishop, &game.black_queen, &game.black_king,
                            &game.white_pawn, &game.white_rook, &game.white_knight, &game.white_bishop, &game.white_queen, &game.white_king};

    // Foreground: dark brown for black pieces, tan for white pieces
    // Using 256-color mode: \033[38;5;Xm
    // const char *dark_sq_bg = "\033[38;5;94m";   // dark brown
    // const char *light_sq_bg = "\033[38;5;180m"; // tan/wheat
    //
    // // Background: black and white squares
    // const char *dark_brown_fg = "\033[48;5;235m"; // dark gray (black square)
    // const char *tan_fg = "\033[48;5;255m";        // near-white (white square)

    // Board square backgrounds: tan and brown
    const char *light_sq_bg = "\033[48;2;210;180;140m"; // tan
    const char *dark_sq_bg = "\033[48;2;101;67;33m";    // dark brown

    // Piece foregrounds: white and black
    const char *white_fg = "\033[38;2;255;255;255m";
    const char *black_fg = "\033[38;2;0;0;0m";

    const char *reset = "\033[0m";

    for (int rank = 8; rank >= 1; --rank) {
        printf("%d ", rank);
        for (int file = 0; file < 8; ++file) {
            int bit = (rank - 1) * 8 + (7 - file);
            bool light_square = (rank + file) % 2 == 0;
            const char *bg = light_square ? light_sq_bg : dark_sq_bg;

            int found = -1;
            for (int p = 0; p < 12; ++p) {
                if (*boards[p] & (1L << bit)) {
                    found = p;
                    break;
                }
            }

            if (found >= 0) {
                const char *fg = (found < 6) ? black_fg : white_fg;

                printf("%s%s %s %s", bg, fg, pieces[found], reset);
            } else {
                printf("%s   %s", bg, reset);
            }
        }
        printf("\n");
    }
    printf("   a  b  c  d  e  f  g  h\n");
}

// __global__ void add_gpu(ChessGame *games) {
//     int index = blockIdx.x * blockDim.x + threadIdx.x;
//
//     if (index < N) {
//         games[index];
//     }
// }

int main() {
    ChessGame game;

    print_game(game);
    // ChessGame *games;
    //
    // cudaMallocManaged(&games, N * sizeof(ChessGame));
    //
    // auto start = std::chrono::steady_clock::now();
    //
    // <<<>>>
    //
    //     cudaDeviceSynchronize();
    //
    // auto end = std::chrono::steady_clock::now();
    // auto duration = end - start;
    //
    // printf("%d items added on gpu in %f seconds.\n", N, duration.count() / 1e9);
    //
    // cudaFree(A);
    // cudaFree(B);
    // cudaFree(C);

    return 0;
}
