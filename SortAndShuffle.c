#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "SortAndShuffle.h"   // Shared constants and function prototypes

// Removes trailing newline from input strings
static void trimNewline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

// Comparison function for alphabetical sorting
static int compareSongs(const void *a, const void *b) {
    const char *sa = (const char *)a;
    const char *sb = (const char *)b;
    return strcmp(sa, sb);
}

// Reads an artist name and its songs, returns 0 to stop input early
int insertSongs(char songsArtist[][MAX_LENGTH],
                int artistNumber,
                char artists[][MAX_LENGTH],
                char allSongs[][MAX_LENGTH],
                int *numOfArtists,
                int numSongsPerArtist[]) {

    int allSongsIdx = (artistNumber - 1) * MAX_SONGS_PER_ARTIST;

    // Read artist name
    while (1) {
        printf("Insert an artist/group name:\n");
        fflush(stdout);

        if (fgets(artists[artistNumber - 1], MAX_LENGTH, stdin) == NULL) {
            return 0;
        }
        trimNewline(artists[artistNumber - 1]);

        if (artists[artistNumber - 1][0] == '\0' && artistNumber > 1) {
            return 0;
        }

        if (artists[artistNumber - 1][0] != '\0') {
            break;
        }

        printf("Artist name cannot be empty. Try again.\n");
    }

    // Read songs for this artist
    int count = 0;
    for (int j = 0; j < MAX_SONGS_PER_ARTIST; j++) {
        printf("Insert song %d for %s\n", j + 1, artists[artistNumber - 1]);
        fflush(stdout);

        if (fgets(songsArtist[j], MAX_LENGTH, stdin) == NULL) {
            break;
        }
        trimNewline(songsArtist[j]);

        if (j > 0 && songsArtist[j][0] == '\0') {
            break;
        }

        strcpy(allSongs[allSongsIdx++], songsArtist[j]);
        count++;
    }

    numSongsPerArtist[artistNumber - 1] = count;
    (*numOfArtists)++;

    return 1;
}

// Sorts all songs alphabetically
void sortSongs(char allSongs[][MAX_LENGTH], int numOfSongs) {
    qsort(allSongs, numOfSongs, sizeof(allSongs[0]), compareSongs);
}

// Shuffles songs while preventing close repeats
void shuffleSongs(char songsToBeShuffled[][MAX_LENGTH], int numOfSongs) {
    int extendedSize = numOfSongs * 2;

    char extendedSongs[extendedSize][MAX_LENGTH];
    char finalShuffled[extendedSize][MAX_LENGTH];
    int used[extendedSize];

    srand((unsigned)time(NULL));

    // Duplicate song list
    for (int i = 0; i < extendedSize; i++) {
        strcpy(extendedSongs[i], songsToBeShuffled[i % numOfSongs]);
    }

    // Fisher–Yates shuffle
    for (int i = extendedSize - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        if (j != i) {
            char temp[MAX_LENGTH];
            strcpy(temp, extendedSongs[i]);
            strcpy(extendedSongs[i], extendedSongs[j]);
            strcpy(extendedSongs[j], temp);
        }
    }

    // Build final playlist with repeat checks
    memset(used, 0, sizeof(used));

    for (int i = 0; i < extendedSize; i++) {
        int idx;

        while (1) {
            idx = rand() % extendedSize;
            if (used[idx]) continue;

            int valid = 1;
            for (int k = 1; k <= 5 && i - k >= 0; k++) {
                if (strcmp(extendedSongs[idx], finalShuffled[i - k]) == 0) {
                    valid = 0;
                    break;
                }
            }

            if (valid) break;
        }

        strcpy(finalShuffled[i], extendedSongs[idx]);
        used[idx] = 1;
    }

    // Print shuffled playlist
    for (int i = 0; i < extendedSize; i++) {
        printf("%s\n", finalShuffled[i]);
    }
}
