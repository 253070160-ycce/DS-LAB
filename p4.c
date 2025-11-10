#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Song {
  char name[1024];
  struct Song *next;
} Song;

Song *last = NULL;
Song *curr = NULL;
void insertSong(const char *songName) {
  Song *newSong = (Song *)malloc(sizeof(Song));
  strcpy(newSong->name, songName);
  if (last == NULL) {
    last = newSong;
    last->next = last;
  } else {
    newSong->next = last->next;
    last->next = newSong;
    last = newSong;
  }
}

void deleteSong(const char *songName) {
  if (last == NULL) {
    printf("Playlist is empty.\n");
    return;
  }

  Song *curr = last->next, *prev = last;
  do {
    if (!strcmp(curr->name, songName)) {
      if (curr == last && curr->next == last) {
        free(curr);
        last = NULL;
      } else {
        prev->next = curr->next;
        if (curr == last)
          last = prev;
        free(curr);
      }
      printf(" Song deleted.\n");
      return;
    }
    prev = curr;
    curr = curr->next;
  } while (curr != last->next);

  printf("Song not found.\n");
}

void playSongs() {
  if (last == NULL) {
    printf("Playlist is empty.\n");
    return;
  }
  if (curr == NULL)
    curr = last;
  printf("Playing song:\n");
  printf("%s", curr->name);
  curr = curr->next;
}

void searchSong(const char *songName) {
  if (last == NULL) {
    printf("Playlist is empty.\n");
    return;
  }

  Song *temp = last->next;
  int pos = 1;
  do {
    if (!strcmp(temp->name, songName)) {
      printf("Found \"%s\" at position %d.\n", songName, pos);
      return;
    }
    temp = temp->next;
    pos++;
  } while (temp != last->next);

  printf("Song not found.\n");
}

void displayPlaylist() {
  if (last == NULL) {
    printf("Playlist is empty.\n");
    return;
  }

  Song *temp = last->next;
  printf("Playlist Songs:\n");
  do {
    printf("%s\n", temp->name);
    temp = temp->next;
  } while (temp != last->next);
}

void countSongs() {
  if (last == NULL) {
    printf("Total songs: 0\n");
    return;
  }

  Song *temp = last->next;
  int count = 0;
  do {
    count++;
    temp = temp->next;
  } while (temp != last->next);

  printf("Total songs: %d", count);
}

int main() {
  int choice;
  char song[1024];

  printf("\n-- MUSIC PLAYLIST --\n");
  printf("1. Insert Song\n");
  printf("2. Delete Song\n");
  printf("3. Play Songs\n");
  printf("4. Search Song\n");
  printf("5. Display Playlist\n");
  printf("6. Count Songs\n");
  printf("0. Exit\n");
  do {
    printf(">> ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      printf("name: ");
      scanf("%s", song);
      insertSong(song);
      break;
    case 2:
      printf("name: ");
      scanf("%s", song);
      deleteSong(song);
      break;
    case 3:
      playSongs();
      break;
    case 4:
      printf("name: ");
      scanf("%s", song);
      searchSong(song);
      break;
    case 5:
      displayPlaylist();
      break;
    case 6:
      countSongs();
      break;
    case 0:
      printf("Exiting playlist.\n");
      break;
    default:
      printf("Invalid choice.\n");
    }
  } while (choice != 0);

  return 0;
}
