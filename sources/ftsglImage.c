#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "ftsglImage.h"

t_ftsglImage	*ftsglImageCreate(const char *path)
{
	t_ftsglImage	*image;

	image = malloc(sizeof(t_ftsglImage));
	if (NULL == image)
		return (NULL);
	image->pixels = stbi_load(path, &image->width, &image->height, &image->channels, 4);
	if (NULL == image->pixels)
	{
		free(image);
		return (NULL);
	}
	if (image->channels < 4)
		image->channels = 4;
	return (image);
}

void	ftsglImageDestroy(t_ftsglImage *image)
{
	free(image->pixels);
	free(image);
	return ;
}
