extern int sceMpegGetPictureRAW8(void *, void *, int);
extern int sceMpegGetPicture(void *, void *, int);
/* Lets the MPEG library decode the next picture of a film into the given pixels, as raw 8-bit data or as finished
 * colours. */
int mpeg2Stream_decodePicture(void *decoder, void *buffer, int stride, unsigned char raw) {
    if (raw)
        return sceMpegGetPictureRAW8(decoder, buffer, stride);
    return sceMpegGetPicture(decoder, buffer, stride);
}
