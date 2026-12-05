#include "opening.h"
#include "assets.h"
#include <SDL3/SDL.h>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
}
#include <algorithm>
#include <format>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
void avcheck(int result) {
    if (result >= 0) return;
    char msg[AV_ERROR_MAX_STRING_SIZE]{};
    av_strerror(result,msg,sizeof(msg));
    throw std::runtime_error(std::string("Opening movie: ") + msg);
}
void check(bool ok) { if (!ok) throw std::runtime_error(SDL_GetError()); }
struct Movie {
    AVFormatContext* file = nullptr;
    AVCodecContext* video = nullptr;
    AVCodecContext* audio = nullptr;
    AVFrame* frame = av_frame_alloc();
    AVPacket* packet = av_packet_alloc();
    SDL_Texture* texture = nullptr;
    SDL_AudioStream* sound = nullptr;
    ~Movie() {
        SDL_DestroyAudioStream(sound);
        SDL_DestroyTexture(texture);
        av_frame_free(&frame);
        av_packet_free(&packet);
        avcodec_free_context(&video);
        avcodec_free_context(&audio);
        avformat_close_input(&file);
    }
    int open_stream(AVMediaType type, AVCodecContext*& decoder) {
        const AVCodec* codec = nullptr;
        int id = av_find_best_stream(file,type,-1,-1,&codec,0);
        avcheck(id);
        decoder = avcodec_alloc_context3(codec);
        if (!decoder) throw std::bad_alloc();
        avcheck(avcodec_parameters_to_context(decoder,file->streams[id]->codecpar));
        avcheck(avcodec_open2(decoder,codec,nullptr));
        return id;
    }
};
std::string path_utf8(const std::filesystem::path& path) {
    auto bytes = std::filesystem::absolute(path).generic_u8string();
    return {bytes.begin(),bytes.end()};
}
}

bool play_opening(SDL_Renderer* r, const std::filesystem::path& archive,
                  const std::filesystem::path& mods, bool smoke) {
    Movie m;
    if (!m.packet || !m.frame) throw std::bad_alloc();
    auto replacement = mods / "afs/25753.bin";
    std::string url;
    if (std::filesystem::exists(replacement)) url = "file:" + path_utf8(replacement);
    else {
        auto entry = archive_entry(archive,0x6499);
        url = std::format("subfile,,start,{},end,{},,:file:{}",entry.offset,
                          uint64_t(entry.offset)+entry.size,path_utf8(archive));
    }
    avcheck(avformat_open_input(&m.file,url.c_str(),av_find_input_format("mpeg"),nullptr));
    avcheck(avformat_find_stream_info(m.file,nullptr));
    int vid = m.open_stream(AVMEDIA_TYPE_VIDEO,m.video);
    int aud = m.open_stream(AVMEDIA_TYPE_AUDIO,m.audio);
    m.texture = SDL_CreateTexture(r,SDL_PIXELFORMAT_IYUV,SDL_TEXTUREACCESS_STREAMING,m.video->width,m.video->height);
    check(m.texture != nullptr);
    SDL_AudioSpec spec{SDL_AUDIO_S16, m.audio->ch_layout.nb_channels, m.audio->sample_rate};
    if (spec.channels != 2) throw std::runtime_error("Expected stereo opening audio");
    if (!smoke && (SDL_WasInit(SDL_INIT_AUDIO) || SDL_InitSubSystem(SDL_INIT_AUDIO))) {
        m.sound = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&spec,nullptr,nullptr);
    }
    if (!smoke && !m.sound) SDL_Log("Opening audio unavailable: %s",SDL_GetError());
    std::vector<int16_t> samples;
    uint64_t start = 0;
    int video_frames = 0;
    int64_t audio_samples = 0;
    bool quit = false, skip = false;
    auto events = [&] {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) quit = true;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
                (e.key.key == SDLK_ESCAPE || e.key.key == SDLK_RETURN)) skip = true;
        }
    };
    auto decode = [&](AVCodecContext* codec, AVPacket* packet) {
        avcheck(avcodec_send_packet(codec,packet));
        for (;;) {
            int result = avcodec_receive_frame(codec,m.frame);
            if (result == AVERROR(EAGAIN) || result == AVERROR_EOF) break;
            avcheck(result);
            auto* f = m.frame;
            if (codec == m.audio) {
                if (f->format != AV_SAMPLE_FMT_S16P || f->ch_layout.nb_channels != 2)
                    throw std::runtime_error("Unexpected ADX sample format");
                samples.resize(size_t(f->nb_samples)*2);
                auto* l = reinterpret_cast<const int16_t*>(f->data[0]);
                auto* right = reinterpret_cast<const int16_t*>(f->data[1]);
                for (int i=0; i<f->nb_samples; ++i) { samples[i*2]=l[i]; samples[i*2+1]=right[i]; }
                if (m.sound) check(SDL_PutAudioStreamData(m.sound,samples.data(),int(samples.size()*2)));
                audio_samples += f->nb_samples;
            } else {
                if (f->format != AV_PIX_FMT_YUV420P || f->width != m.video->width || f->height != m.video->height)
                    throw std::runtime_error("Unexpected opening video format");
                if (!video_frames) {
                    start = SDL_GetTicksNS();
                    if (m.sound) check(SDL_ResumeAudioStreamDevice(m.sound));
                }
                auto rate = m.file->streams[vid]->r_frame_rate;
                if (rate.num <= 0 || rate.den <= 0) throw std::runtime_error("Invalid opening frame rate");
                uint64_t due = start + av_rescale(video_frames,1000000000LL * rate.den,rate.num);
                while (!smoke && !quit && !skip && SDL_GetTicksNS() < due) {
                    events();
                    SDL_Delay(1);
                }
                if (quit || skip) return;
                check(SDL_UpdateYUVTexture(m.texture,nullptr,f->data[0],f->linesize[0],
                      f->data[1],f->linesize[1],f->data[2],f->linesize[2]));
                SDL_FRect screen{0,0,640,480};
                check(SDL_SetRenderDrawColor(r,0,0,0,255));
                check(SDL_RenderClear(r));
                check(SDL_RenderTexture(r,m.texture,nullptr,&screen));
                check(SDL_RenderPresent(r));
                ++video_frames;
            }
        }
    };
    while (!quit && !skip) {
        events();
        int result = av_read_frame(m.file,m.packet);
        if (result == AVERROR_EOF) {
            decode(m.video,nullptr);
            decode(m.audio,nullptr);
            if (m.sound) {
                check(SDL_FlushAudioStream(m.sound));
                while (!quit && !skip && SDL_GetAudioStreamQueued(m.sound) > 0) { events(); SDL_Delay(5); }
            }
            break;
        }
        avcheck(result);
        if (m.packet->stream_index == vid) decode(m.video,m.packet);
        else if (m.packet->stream_index == aud) decode(m.audio,m.packet);
        av_packet_unref(m.packet);
    }
    if (!skip && !quit && (!video_frames || !audio_samples)) throw std::runtime_error("Empty opening sequence");
    std::cout << "Opening playback: " << video_frames << " frames, " << audio_samples << " stereo samples\n";
    return !quit;
}
