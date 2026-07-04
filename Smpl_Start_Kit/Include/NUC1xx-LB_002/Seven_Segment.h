#ifndef __Seven_Segment_H__
#define __Seven_Segment_H__


extern unsigned char seg_display[4];


extern void show_seven_segment(unsigned char no, unsigned char number);
extern void close_seven_segment(void);
extern void scan_seven_segment(void);
extern void update_seven_segment(void);
#endif
