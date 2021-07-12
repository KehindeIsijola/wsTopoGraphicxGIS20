#pragma once

// Header file for downloader.


#ifndef DOWNLOAD_H
#define DOWNLOAD_H

//#include <iostream>
#include <string>
#include <windows.h>
#include <wininet.h>
#include <fstream>

using namespace std;

const int MAX_ERRMSG_SIZE = 80;
const int MAX_FILENAME_SIZE = 512;
const int BUF_SIZE = 10240;             // 10 KB


// Exception class for donwload errors;
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif


/////////////////////////////////////////////////////////////////////////////
// CDownload dialog

class CLASS_DECL_TPMS DLExc
{
private:
    char err[MAX_ERRMSG_SIZE];
public:
    DLExc(char *exc)
    {
        if(strlen(exc) < MAX_ERRMSG_SIZE)
            strcpy_s(err, exc);
    }

    // Return a pointer to the error message
    const char *geterr()
    {
        return err;
    }
};


// A class for downloading files from the internet
#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS   __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS   __declspec(dllimport)
#endif

class CLASS_DECL_TPMS  CDownload
{
private:
    static bool ishttp(char *url);
    static bool httpverOK(HINTERNET hIurl);
    static bool getfname(char *url, char *fname);
    static unsigned long openfile(char *url, bool reload, ofstream &fout);
public:
	bool update;
    bool download(CString fileName, CString url, bool reload=false);//, void (*update)(unsigned long, unsigned long)=NULL);
    int downloadByRecord(CString fileName, CString accessCode, CString userName);//by record
	int GetCurDir(CString& filepath);
};


#endif