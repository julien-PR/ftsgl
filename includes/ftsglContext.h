#ifndef FTSGL_CONTEXT_H
# define FTSGL_CONTEXT_H

# define GLEW_STATIC
# include <GL/glew.h>
# include <GLFW/glfw3.h>

typedef void	(*t_ftsglFrameUpdateFunc)(void *ptr);

typedef void	(*t_ftsglKeyFunc)(void *ptr, int key, int scancode, int action, int mods);

typedef void	(*t_ftsglWindowcloseFunc)(void *ptr);

typedef void	(*t_ftsglFramebuffersizeFunc)(void *ptr, int width, int height);

typedef struct s_ftsglContextInfo
{
	int			width;
	int			height;
	const char	*title;
}	t_ftsglContextInfo;

typedef struct s_ftsglContext
{
	GLFWwindow					*win;
	t_ftsglFrameUpdateFunc		update_func;
	t_ftsglKeyFunc				key_func;
	t_ftsglWindowcloseFunc		window_close_func;
	t_ftsglFramebuffersizeFunc	frame_buffer_size_func;
}	t_ftsglContext;

t_ftsglContext	*ftsglContextInit(t_ftsglContextInfo info);

void	ftsglLoop(t_ftsglContext *context);

void	ftsglContextDestroy(t_ftsglContext *context);

void	ftsglSetFrameUpdateCallback(t_ftsglContext *context, t_ftsglFrameUpdateFunc fn);

void	ftsglSetKeyCallback(t_ftsglContext *context, t_ftsglKeyFunc fn);

void	ftsglSetWindowCloseCallback(t_ftsglContext *context, t_ftsglWindowcloseFunc fn);

void	ftsglSetFrameBufferSizeCallback(t_ftsglContext *context, t_ftsglFramebuffersizeFunc fn);

#endif
