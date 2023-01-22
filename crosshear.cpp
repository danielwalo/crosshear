#include <chrono>
#include <thread>
#include <iostream>
#include <fstream>
#include <opencv2/highgui.hpp>
#include <AL/al.h>
#include <AL/alc.h>
using namespace std;
using namespace cv;

ALCdevice* device;
ALCcontext* context;
ALuint buffer, source;
int samplerate, fsize;
char* wave;
float xPos, yPos, zPos;
bool playing;

int convertToInt(char* buffer, int len) {
	int a = 0;
	for (int i = 0; i < len; i++) {
		((char*)&a)[i] = buffer[i];
	}
	return a;
}

char* loadWAV(const char* fn, int& samplerate, int& fsize) {
	char buffer[4];
	ifstream in(fn, ios::binary);
	in.read(buffer, 4); // RIFF
	in.read(buffer, 4); // Chunk size
	in.read(buffer, 4); // WAVE
	in.read(buffer, 4); // fmt 
	in.read(buffer, 4); // 16
	in.read(buffer, 2); // 1
	in.read(buffer, 2);
	in.read(buffer, 4);
	samplerate = convertToInt(buffer, 4);
	in.read(buffer, 4); // ByteRate
	in.read(buffer, 2); // BlockAlign
	in.read(buffer, 2);
	in.read(buffer, 4); // data
	in.read(buffer, 4);
	fsize = convertToInt(buffer, 4);
	char* data = new char[fsize];
	in.read(data, fsize);
	return data;
}

void init() {
	device = alcOpenDevice(NULL);
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);

	alListener3f(AL_POSITION, 0, 0, 1);
	ALfloat listenerOri[] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f };
	alListenerfv(AL_ORIENTATION, listenerOri);

	alGenBuffers(1, &buffer);
	wave = loadWAV("C:/Users/danie/source/repos/crosshear/data/tone.wav", samplerate, fsize);
	alBufferData(buffer, AL_FORMAT_MONO16, wave, fsize, samplerate);

	alGenSources(1, &source);
	alSourcei(source, AL_BUFFER, buffer);
	alSourcei(source, AL_LOOPING, 1);
	alDistanceModel(AL_NONE);
}

void play() {
	alSourcePlay(source);
	playing = true;
}

void stop() {
	alSourceStop(source);
	playing = false;
}

void pos(float x, float y, float z) {
	alSource3f(source, AL_POSITION, x, y, z);
}

void pitch(float pitch) {
	alSourcef(source, AL_PITCH, pitch);
}

void cleanUp() {
	alDeleteSources(1, &source);
	alDeleteBuffers(1, &buffer);
	delete[] wave;
	alcDestroyContext(context);
	alcCloseDevice(device);
}

void sleep(int ms) {
	this_thread::sleep_for(chrono::milliseconds(ms));
}

int main() {
	init();
	pos(0, 1, 0);
	pitch(0.2);
	play();
	for (int i = -100; i <= 100; i++) {
		pos(i/10, 10, 0);
		sleep(100);
	}
	stop();
	cleanUp();
	return 0;
}