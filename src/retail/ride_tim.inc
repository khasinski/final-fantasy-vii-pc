// Included by jet/jet.c and highway/highway_track.c, see ride.h.

// Upload the picture and the palette of every image in a TIM file.
void RideLoadTim(u32* tim) {
    TIM_IMAGE timimg;

    OpenTIM(tim);

    while (ReadTIM(&timimg)) {
        if (timimg.caddr) {
            LoadImage(timimg.crect, timimg.caddr);
        }
        if (timimg.paddr) {
            LoadImage(timimg.prect, timimg.paddr);
        }
    }
}
