/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** sounds_playing_music
*/

#include "sounds/sounds.h"

sfMusic *sounds_playing_music(void)
{
    sfMusic *music = sfMusic_createFromFile("assets/minecraft.ogg");

    if (!music)
        return NULL;
    sfMusic_setLoop(music, sfTrue);
    sfMusic_play(music);
    sfMusic_setVolume(music, 100);
    return music;
}
