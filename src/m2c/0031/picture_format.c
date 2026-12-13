extern int sceMpegGetPictureRAW8(void *, void *, int);
extern int sceMpegGetPicture(void *, void *, int);
int func_00319F14(void *decoder, void *buffer, int stride, unsigned char raw) {
    if (raw)
        return sceMpegGetPictureRAW8(decoder, buffer, stride);
    return sceMpegGetPicture(decoder, buffer, stride);
}
