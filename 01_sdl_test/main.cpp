#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

int main(int, char **) {
	// 初始化 SDL
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		std::cout << "SDL_Init Error: " << SDL_GetError() << std::endl;
		return 1;
	}

	// 创建窗口和渲染器
	SDL_Window *window = SDL_CreateWindow("Hello world", 100, 100, 1600, 1600, SDL_WINDOW_SHOWN);
	SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	// 初始化 SDL_image，用于展示图片
	if (IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) != (IMG_INIT_PNG | IMG_INIT_JPG)) {
		std::cerr << "IMG_Init Error: " << IMG_GetError() << std::endl;
		return 1;
	}

	// 加载图片
	SDL_Texture *texture = IMG_LoadTexture(renderer, "assets/pictures/hello.png");

	// 初始化 SDL_mixer，用于播放音乐
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
		std::cerr << "Mix_OpenAudio Error: " << Mix_GetError() << std::endl;
		return 1;
	}

	// 加载音乐
	Mix_Music *music = Mix_LoadMUS("assets/songs/君往何处.mp3");
	Mix_PlayMusic(music, -1);

	// 初始化 SDL_ttf, 用于显示文字
	if (TTF_Init() != 0) {
		std::cerr << "TTF_Init Error: " << TTF_GetError() << std::endl;
		return 1;
	}

	// 加载字体
	TTF_Font *font = TTF_OpenFont("assets/ttf/lxgw-wenkai-v1.530/LXGWWenKaiMono-Regular.ttf", 24);
	// 设置文本纹理
	SDL_Color color = {255, 255, 255};
	SDL_Surface *surface = TTF_RenderUTF8_Solid(font, "Hello, World! 杭校C9联盟", color);
	SDL_Texture *textexture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);

	// 主循环：处理事件并逐帧渲染
	while (true) {
		// 处理事件
		SDL_Event event;
		if (SDL_PollEvent(&event)) {
			// 点击关闭按钮则退出
			if (event.type == SDL_QUIT) {
				break;
			}
		}

		// 清空画面
		SDL_RenderClear(renderer);

		// 绘制红色矩形
		SDL_Rect rect1 = {100, 100, 100, 100};
		SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
		SDL_RenderFillRect(renderer, &rect1);
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

		// 绘制图片
		SDL_Rect rect2 = {200, 200, 300, 400};
		SDL_RenderCopy(renderer, texture, NULL, &rect2);

		// 绘制文字
		SDL_Rect rect_ttf = {500, 300, 1000, 300};
		SDL_RenderCopy(renderer, textexture, NULL, &rect_ttf);

		// 显示到屏幕
		SDL_RenderPresent(renderer);
	}

	// 释放图片资源
	SDL_DestroyTexture(texture);
	IMG_Quit();

	// 释放音乐资源
	Mix_FreeMusic(music);
	Mix_CloseAudio();
	Mix_Quit();

	// 释放文字资源（surface 已在上面创建纹理后释放，此处无需再释放）
	SDL_DestroyTexture(textexture);
	TTF_CloseFont(font);
	TTF_Quit();

	// 销毁渲染器和窗口
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	// 退出 SDL
	SDL_Quit();

	return 0;
}