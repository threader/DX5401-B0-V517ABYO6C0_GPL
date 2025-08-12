
#define MAX_COMMON_LEN 128

typedef struct twamp_timestamp
{
    uint32_t integer;
    uint32_t fractional;
} TWAMPTimestamp;

#define TWL_MSG_SIZE 1472 


struct SenderHeader
{
    uint32_t seq_number;
    TWAMPTimestamp time;
    uint16_t error_estimate;
    uint8_t padding[TWL_MSG_SIZE - 14];
};


struct ReflectorHeader
{
    uint32_t seq_number;
    TWAMPTimestamp time;
    uint16_t error_estimate;
    uint8_t mbz1[2];
    TWAMPTimestamp receive_time;
    uint32_t sender_seq_number;
    TWAMPTimestamp sender_time;
    uint16_t sender_error_estimate;
    uint8_t mbz2[2];
    uint8_t sender_ttl;
    uint8_t sender_tos;
    uint8_t padding[TWL_MSG_SIZE - 42];
};

typedef struct auth_test_packet
{
    uint32_t seq_number;
    uint8_t mbz1[12];
    TWAMPTimestamp time;
    uint8_t error_estimate;
    uint8_t mbz2[6];
    uint8_t hmac[16];
    uint8_t padding[57];
} SenderAPacket;
// void timeval_to_timestamp(const struct timeval *tv, TWAMPTimestamp *ts);
// void timestamp_to_timeval(const TWAMPTimestamp *ts, struct timeval *tv);
// uint64_t get_usec(const TWAMPTimestamp *ts);
// TWAMPTimestamp get_timestamp();
// uint64_t get_time_difference(const TWAMPTimestamp *tv, const TWAMPTimestamp *ts);


static inline void timeval_to_timestamp(const struct timeval *tv, TWAMPTimestamp * ts)
{
    if (!tv || !ts)
        return;

    /* Unix time to NTP */
    ts->integer = tv->tv_sec + 2208988800uL;
    ts->fractional = (uint32_t) ((double)tv->tv_usec * ((double)(1uLL << 32)/ (double)1e6));
    ts->integer = htonl(ts->integer);
    ts->fractional = htonl(ts->fractional);
}
 static inline void timestamp_to_timeval(const TWAMPTimestamp * ts, struct timeval *tv)
{
    if (!tv || !ts)
        return;

    TWAMPTimestamp ts_host_ord;

    ts_host_ord.integer = ntohl(ts->integer);
    ts_host_ord.fractional = ntohl(ts->fractional);

    /* NTP to Unix time */
    tv->tv_sec = ts_host_ord.integer - 2208988800uL;
    tv->tv_usec = (uint32_t) (double)ts_host_ord.fractional * (double)1e6
        / (double)(1uLL << 32);
}

 static inline TWAMPTimestamp get_timestamp()
{
    struct timeval tv;
    TWAMPTimestamp ts;
    gettimeofday(&tv, NULL);
    timeval_to_timestamp(&tv, &ts);
    return ts;
}

static inline uint64_t get_usec(const TWAMPTimestamp * ts)
{
    struct timeval tv;
    timestamp_to_timeval(ts, &tv);

    return tv.tv_sec * 1000000 + tv.tv_usec;
}



static inline uint64_t get_time_difference(const TWAMPTimestamp *tv, const TWAMPTimestamp *ts)
{
    uint64_t tv_usec = get_usec(tv);
    uint64_t ts_usec = get_usec(ts);
    if(0==tv_usec || 0==ts_usec)
    {
    	return 0;
    }

   if (ts_usec > tv_usec) {
       printf( "diff error %u < %u\n",tv_usec ,ts_usec );
        return 0;
    }
    return tv_usec - ts_usec;
}
static inline uint64_t get_time_difference_sync(const TWAMPTimestamp *tv, const TWAMPTimestamp *ts)
{
    uint64_t tv_usec = get_usec(tv);
    uint64_t ts_usec = get_usec(ts);
    if(0==tv_usec || 0==ts_usec)
    {
    	return 0;
    }

       if (ts_usec > tv_usec || (tv_usec -ts_usec)>100000 ) {
        return 0;
    }
    return tv_usec - ts_usec;
}