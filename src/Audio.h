#pragma once
#include "Utility.h"

class Audio {
    public:
        std::vector<MIX_Audio*> audioList;
        std::vector<MIX_Track*> trackList;

        void createMixer();
        MIX_Track* createTrack();
        MIX_Audio* loadAudio(std::string path);
        std::vector<MIX_Audio*> loadAudiosFrom(const std::vector<std::string>& pathList);
        void addAudio(MIX_Track *track, MIX_Audio *audio);
        void playTrack(MIX_Track *track);
        MIX_Mixer* getMixer();
        MIX_Audio* getBGAudio();

        void quit();
    
    private:
        MIX_Mixer *mixer;
        int bgtype = 1;
};
