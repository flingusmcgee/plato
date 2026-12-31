#include "Audio.h"

void Audio::createMixer() {
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (!mixer) {
        SDL_Log("Create mixer failed: %s", SDL_GetError());
    }
}

MIX_Track* Audio::createTrack() {
    MIX_Track *track = MIX_CreateTrack(mixer);
    if (!track) {
        SDL_Log("Create audio track failed: %s", SDL_GetError());
    }
    return track;
}

MIX_Audio* Audio::loadAudio(std::string path) {
    MIX_Audio *audio = MIX_LoadAudio(mixer, path.c_str(), true);
    if (!audio) {
        SDL_Log("Audio load failed: %s", SDL_GetError());
    }
    return audio;
}

std::vector<MIX_Audio*> Audio::loadAudiosFrom(const std::vector<std::string>& pathList) {
    std::vector<MIX_Audio*> convertedList;
    for (std::string path : pathList) {
        convertedList.push_back(loadAudio(path));
    }
    return convertedList;
}

void Audio::addAudio(MIX_Track *track, MIX_Audio *audio) {
    if (!MIX_SetTrackAudio(track, audio)) {
        SDL_Log("Add audio failed: %s", SDL_GetError());
    }
}

void Audio::playTrack(MIX_Track *track) {
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
    if (!MIX_PlayTrack(track, props)) {
        SDL_Log("Play track failed: %s", SDL_GetError());
    }
}

MIX_Mixer* Audio::getMixer() {
    return mixer;
}

MIX_Audio* Audio::getBGAudio() {
    return audioList[bgtype];
}

void Audio::quit() {
    for (MIX_Audio *audio : audioList) {
        MIX_DestroyAudio(audio);
    }
    for (MIX_Track *track : trackList) {
        MIX_DestroyTrack(track);
    }
    MIX_DestroyMixer(getMixer());
}
