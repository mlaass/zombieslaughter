#pragma once

#include <allegro.h>

// Design resolution: game logic + art are authored for this. The live render
// buffer is display/scale (see CGrafics::Init) and may be a bit larger.
#define BASE_W 640
#define BASE_H 480

class CGrafics
{
private:	
	CGrafics(void);
	virtual ~CGrafics(void);

	static CGrafics *m_instance;
public:
	BITMAP * m_buffer;

	static CGrafics* GetInstance(void);
	static void DestroyInstance(void);
	int Init(int w, int h, int c, bool window);
	void StartFrame(void);
	void EndFrame(void);
	int m_ticks;
	int m_scale;      // integer upscale factor from buffer to screen
	bool m_debug;
};

#define GFX CGrafics::GetInstance()
#define GFXBUF CGrafics::GetInstance()->m_buffer
// Logical game dimensions = the render buffer's actual size (display/scale).
#define GAME_W (CGrafics::GetInstance()->m_buffer->w)
#define GAME_H (CGrafics::GetInstance()->m_buffer->h)