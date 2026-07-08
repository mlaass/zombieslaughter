#include "grafics.h"
#include "fps.h"


void Count_Frames()
{
    fps = frame_counter;
    frame_counter = 0;
}
END_OF_FUNCTION(Count_Frames);

void Count_Ticks()
{
    tick_counter++;
}
END_OF_FUNCTION(Count_Ticks);

void Fps_Init()
{
	if(!fps_inited)
	{
		LOCK_VARIABLE(fps);
		LOCK_VARIABLE(frame_counter);
		LOCK_FUNCTION(Count_Frames);
		install_int_ex(Count_Frames, BPS_TO_TIMER(1));

		LOCK_VARIABLE(tick_counter);
		LOCK_FUNCTION(Count_Ticks);
		install_int_ex(Count_Ticks, MSEC_TO_TIMER(1));

		fps_inited = true;
	}
}

CGrafics::CGrafics(void)
: m_ticks(1)
, m_debug(false)
,m_buffer(NULL)
{
}

CGrafics::~CGrafics(void)
{
}
CGrafics*CGrafics::m_instance=0;
CGrafics* CGrafics::GetInstance(void)
{
	if(!CGrafics::m_instance)
		CGrafics::m_instance= new CGrafics;

	return CGrafics::m_instance;
}

void CGrafics::DestroyInstance(void)
{	
	if(CGrafics::m_instance)
		delete CGrafics::m_instance;
}

int CGrafics::Init(int w, int h, int c, bool window)
{
	int card= (window)? GFX_AUTODETECT_WINDOWED:GFX_AUTODETECT_FULLSCREEN  ;
	set_color_depth(c);
	if(set_gfx_mode(card, w, h,0,0))
	{
		return 1;
	}
	Fps_Init();

	// Closest integer pixel-multiple of the base design resolution.
	double s = MIN(w / (double)BASE_W, h / (double)BASE_H);
	m_scale = MAX(1, (int)(s + 0.5));
	// Render buffer = display / scale, rounded up so an integer upscale
	// overfills the screen (view extends slightly; no letterbox bars).
	int bw = (w + m_scale - 1) / m_scale;
	int bh = (h + m_scale - 1) / m_scale;
	m_buffer= create_bitmap(bw, bh);
	if(!m_buffer)
		return 1;
	return 0;
}

void CGrafics::StartFrame(void)
{
	// tick_counter is left free-running as a 1ms clock for CGame::Loop's
	// fixed-timestep accumulator; m_ticks is set there to the sim step.
    acquire_bitmap(m_buffer);

	clear_to_color(m_buffer, makecol(0,100,200));
}

void CGrafics::EndFrame(void)
{	
	if(m_debug)
		textprintf(m_buffer,font,0,0,makecol(128,128,128),"buf: %dx%d x%d, scr: %dx%d, fps: %d, ticks: %d", m_buffer->w,m_buffer->h,m_scale,SCREEN_W,SCREEN_H,fps,m_ticks);

	release_bitmap(m_buffer);
	// Integer upscale, centred; overfills so the whole screen is covered.
	int dw = m_buffer->w * m_scale, dh = m_buffer->h * m_scale;
	stretch_blit(m_buffer, screen, 0,0, m_buffer->w, m_buffer->h,
	             (SCREEN_W-dw)/2, (SCREEN_H-dh)/2, dw, dh);
	frame_counter++;
}
