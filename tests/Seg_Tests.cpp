#include "CppUTest/TestHarness.h"

extern "C"
{
	/*
	 * C-only include files
	 */    
    #include "sevenseg.h"
    #include "options.h"
}

TEST_GROUP(SegTests)
{
    void setup()
    {
    }

    void teardown()
    {
    }
};

static const segmentLUT_t segmentLUT[] = {
  	{'0', 63},
    {'1', 6},
    {'2', 91},
    {'3', 79},
    {'4', 102},
    {'5', 109},
    {'6', 125},
    {'7', 7},
    {'8', 127},
    {'9', 111},	
};

TEST(SegTests, no_leadz_1)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 1;
    struct bw_options_t bw_opts = {.show_leading_zeros = 0};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[tsecs].segs, segs[3].segs);
    LONGS_EQUAL(0, segs[2].segs);
    LONGS_EQUAL(0, segs[1].segs);
    LONGS_EQUAL(0, segs[0].segs);
}

TEST(SegTests, leadz_1)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 1;
    struct bw_options_t bw_opts = {.show_leading_zeros = 1};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[tsecs].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[0].segs);
}

TEST(SegTests, no_leadz_8)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 8;
    struct bw_options_t bw_opts = {.show_leading_zeros = 0};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[tsecs].segs, segs[3].segs);
    LONGS_EQUAL(0, segs[2].segs);
    LONGS_EQUAL(0, segs[1].segs);
    LONGS_EQUAL(0, segs[0].segs);
}

TEST(SegTests, leadz_8)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 8;
    struct bw_options_t bw_opts = {.show_leading_zeros = 1};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[tsecs].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[0].segs);
}

TEST(SegTests, no_leadz_12)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 12;
    struct bw_options_t bw_opts = {.show_leading_zeros = 0};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[2].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[1].segs, segs[2].segs);
    LONGS_EQUAL(0, segs[1].segs);
    LONGS_EQUAL(0, segs[0].segs);
}

TEST(SegTests, leadz_12)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 12;
    struct bw_options_t bw_opts = {.show_leading_zeros = 1};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[2].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[1].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[0].segs);
}

TEST(SegTests, no_leadz_1234)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 12*60 + 34;
    struct bw_options_t bw_opts = {.show_leading_zeros = 0};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[4].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[3].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[2].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[1].segs, segs[0].segs);
}

TEST(SegTests, leadz_1234)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 12*60 + 34;
    struct bw_options_t bw_opts = {.show_leading_zeros = 1};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[4].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[3].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[2].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[1].segs, segs[0].segs);
}

TEST(SegTests, no_leadz_15min)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 15*60;
    struct bw_options_t bw_opts = {.show_leading_zeros = 0};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[0].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[5].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[1].segs, segs[0].segs);
    
    //check 14:59
    --tsecs;
    res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[9].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[5].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[4].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[1].segs, segs[0].segs);    
}

TEST(SegTests, no_leadz_60min)
{
    segmentLUT_t segs[4];
    unsigned int tsecs = 60*60;
    struct bw_options_t bw_opts = {.show_leading_zeros = 0};
    bool res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[0].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[0].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[6].segs, segs[0].segs);

    //check 59:59
    --tsecs;
    res = secs_to_4segs(tsecs, segs, bw_opts);
    LONGS_EQUAL(true, res);
    LONGS_EQUAL(segmentLUT[9].segs, segs[3].segs);
    LONGS_EQUAL(segmentLUT[5].segs, segs[2].segs);
    LONGS_EQUAL(segmentLUT[9].segs, segs[1].segs);
    LONGS_EQUAL(segmentLUT[5].segs, segs[0].segs);    
}

TEST(SegTests, char_to_segs_in_range)
{
    segmentLUT_t segs[4];
    for (char c = '0'; c <= '9'; c++)
    {
        bool res = char_to_segs(c, segs);
        LONGS_EQUAL(segmentLUT[c-'0'].segs, segs->segs);
        LONGS_EQUAL(true, res);
    }
}

TEST(SegTests, char_to_segs_out_range)
{
    segmentLUT_t segs[4];   
    bool res = char_to_segs('9'+1, segs);        
    LONGS_EQUAL(false, res);
    res = char_to_segs('0'-1, segs);        
    LONGS_EQUAL(false, res);    
}
