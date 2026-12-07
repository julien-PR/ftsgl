#ifndef FTSGL_IMAGE_H
# define FTSGL_IMAGE_H

# include <stdlib.h>
#include <arpa/inet.h>
# define GLEW_STATIC
# include <GL/glew.h>
# include "libmem.h"
# include "libfile.h"

typedef struct s_ftsglImage
{
	int		width;
	int		height;
	int		channels;
	void	*pixels;
}	t_ftsglImage;

t_ftsglImage	*ftsglImageCreate(const char *path);

void	ftsglImageDestroy(t_ftsglImage *image);

#endif
