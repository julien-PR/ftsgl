#ifndef FTSGL_CONTEXT_H
# define FTSGL_CONTEXT_H

# define GLEW_STATIC
# include <GL/glew.h>
# include <GLFW/glfw3.h>

typedef void	(*t_ftsglFrameUpdateFunc)(void *ptr);

typedef void	(*t_ftsglKeyFunc)(void *ptr, int key, int scancode, int action, int mods);

typedef void	(*t_ftsglWindowcloseFunc)(void *ptr);

typedef void	(*t_ftsglFramebuffersizeFunc)(void *ptr, int width, int height);

typedef struct s_ftsglCallBackFunc
{
	void	*fun;
	void	*arg;
}	t_ftsglCallBackFunc;

typedef struct s_ftsglContextInfo
{
	int			width;
	int			height;
	const char	*title;
}	t_ftsglContextInfo;

typedef struct s_ftsglContext
{
	GLFWwindow			*win;
	t_ftsglCallBackFunc	cbfn_update;
	t_ftsglCallBackFunc	cbfn_key;
	t_ftsglCallBackFunc	cbfn_frame_buffer_size;
	t_ftsglCallBackFunc	cbfn_window_close;
}	t_ftsglContext;

t_ftsglContext	*ftsglContextInit(t_ftsglContextInfo info);

void	ftsglLoop(t_ftsglContext *context);

void	ftsglContextDestroy(t_ftsglContext *context);

void	ftsglSetFrameUpdateCallback(t_ftsglContext *context, t_ftsglFrameUpdateFunc fn, void *arg);

void	ftsglSetKeyCallback(t_ftsglContext *context, t_ftsglKeyFunc fn, void *arg);

void	ftsglSetWindowCloseCallback(t_ftsglContext *context, t_ftsglWindowcloseFunc fn, void *arg);

void	ftsglSetFrameBufferSizeCallback(t_ftsglContext *context, t_ftsglFramebuffersizeFunc fn, void *arg);

#endif
