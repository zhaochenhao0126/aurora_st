#ifndef __AUROIMAGE_H_
#define __AUROIMAGE_H_


#include "main.h"

#define LOGO_IMAGE_BASE_ADDR	0x300000
#define LOGO_IMAGE_SIZE			0x100000


#define GIF_IMAGE_BASE_ADDR	LOGO_IMAGE_BASE_ADDR + LOGO_IMAGE_SIZE
#define GIF_IMAGE_SIZE			0x800000

#define PHOTO_IMAGE_BASE_ADDR 	GIF_IMAGE_BASE_ADDR + GIF_IMAGE_SIZE
#define PHOTO_IMAGE_SIZE		0x200000


void delete_logo_image();
void update_logo_image( uint32_t offset , uint8_t *buff , uint16_t len);

void delete_gif_image();
void update_gif_image( uint32_t offset , uint8_t *buff , uint16_t len );


void delete_photo_image();
void update_photo_image( uint32_t offset , uint8_t *buff , uint16_t len);

#endif