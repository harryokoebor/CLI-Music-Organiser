#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "SortAndShuffle.h"   // Declarations for sorting and shuffling functions

// Limits for artists, songs, and string lengths
#define MAX_ARTISTS 4
#define MAX_SONGS_PER_ARTIST 3
#define MAX_LENGTH 80

int main(void) {

   // Display program banner using ASCII art
puts("H   H  AAAAA  RRRR   RRRR   Y   Y");
puts("H   H  A   A  R   R  R   R   Y Y ");
puts("HHHHH  AAAAA  RRRR   RRRR     Y  ");
puts("H   H  A   A  R  R   R  R     Y  ");
puts("H   H  A   A  R   R  R   R    Y  ");

    // Arrays for storing artists and songs
    char artists[MAX_ARTISTS][MAX_LENGTH];
    char songs[MAX_ARTISTS][MAX_SONGS_PER_ARTIST][MAX_LENGTH];
    char allSongs[MAX_ARTISTS * MAX_SONGS_PER_ARTIST][MAX_LENGTH];

    int numArtists = 0;                         // Tracks how many artists were entered
    int songsPerArtist[MAX_ARTISTS] = {0};      // Tracks song count per artist

    // Collect artist and song information
    for (int i = 0; i < MAX_ARTISTS; i++) {
        int continueInput = insertSongs(
            songs[i],
            i + 1,
            artists,
            allSongs,
            &numArtists,
            songsPerArtist
        );

        if (!continueInput) {
            break; // Stop input early if requested
        }
    }

    // Echo back the entered data
    printf("\nArtists and Songs Entered:\n");
    for (int i = 0; i < numArtists; i++) {
        printf("%s\n", artists[i]);
        for (int j = 0; j < songsPerArtist[i]; j++) {
            printf("  %s\n", songs[i][j]);
        }
    }

    // Determine total number of songs stored
    int totalSongs = numArtists * MAX_SONGS_PER_ARTIST;

    // Sort songs alphabetically
    sortSongs(allSongs, totalSongs);

    printf("\nAlphabetically Sorted Songs:\n");
    for (int i = 0; i < totalSongs; i++) {
        printf("%s\n", allSongs[i]);
    }

    // Randomise song order while avoiding early repeats
    printf("\nShuffled Songs:\n");
    shuffleSongs(allSongs, totalSongs);

    return 0;
}
