#ifndef CPU_TIME_H
#define CPU_TIME_H
#ifdef _WIN32
#include <time.h>
static double getcputime()
{
	return 1.0 * clock() / CLOCKS_PER_SEC;
}
#else
#include <sys/time.h>
double getcputime()
{
	struct timeval tmv;
	gettimeofday(&tmv, NULL);
	return tmv.tv_sec * 1.0 + tmv.tv_usec / 1000000.0;
}
#endif
static double record_time[128] = { 0.0 };
static int i_record = 0;
static double tic()
{
	i_record++;
	i_record = i_record % 128;
	record_time[i_record] = getcputime();
	return record_time[i_record];
}

static double toc()
{
	double time = getcputime() - record_time[i_record];
	i_record--;
	return time;
}
#endif // !CPU_TIME_H