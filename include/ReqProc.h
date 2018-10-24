/*
 * ReqProc.h
 *
 *  Created on: Oct 10, 2018
 *      Author: Raghavendra
 */

#ifndef REQPROC_H_
#define REQPROC_H_

#include "jsmn.h"

int jsonget(const char *, jsmntok_t *, const char *, char *, int );
void ReqProc(char *,char *, int);


#endif /* REQPROC_H_ */
