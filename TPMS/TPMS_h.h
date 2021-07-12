

/* this ALWAYS GENERATED file contains the definitions for the interfaces */


 /* File created by MIDL compiler version 8.01.0622 */
/* at Tue Jan 19 04:14:07 2038
 */
/* Compiler settings for TPMS.odl:
    Oicf, W1, Zp8, env=Win32 (32b run), target_arch=X86 8.01.0622 
    protocol : dce , ms_ext, c_ext, robust
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
/* @@MIDL_FILE_HEADING(  ) */



/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 500
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif /* __RPCNDR_H_VERSION__ */


#ifndef __TPMS_h_h__
#define __TPMS_h_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

/* Forward Declarations */ 

#ifndef __IExcelAuto_FWD_DEFINED__
#define __IExcelAuto_FWD_DEFINED__
typedef interface IExcelAuto IExcelAuto;

#endif 	/* __IExcelAuto_FWD_DEFINED__ */


#ifndef __ExcelAuto_FWD_DEFINED__
#define __ExcelAuto_FWD_DEFINED__

#ifdef __cplusplus
typedef class ExcelAuto ExcelAuto;
#else
typedef struct ExcelAuto ExcelAuto;
#endif /* __cplusplus */

#endif 	/* __ExcelAuto_FWD_DEFINED__ */


#ifdef __cplusplus
extern "C"{
#endif 



#ifndef __TPMS_LIBRARY_DEFINED__
#define __TPMS_LIBRARY_DEFINED__

/* library TPMS */
/* [version][uuid] */ 


DEFINE_GUID(LIBID_TPMS,0x29DCD75A,0x9E0D,0x11D5,0x80,0x8A,0x85,0xF9,0xBB,0x6F,0x10,0x62);

#ifndef __IExcelAuto_DISPINTERFACE_DEFINED__
#define __IExcelAuto_DISPINTERFACE_DEFINED__

/* dispinterface IExcelAuto */
/* [uuid] */ 


DEFINE_GUID(DIID_IExcelAuto,0xBE86E3FC,0x3CE3,0x4000,0xA8,0x79,0xE9,0x8C,0x8B,0xD7,0x0A,0xE9);

#if defined(__cplusplus) && !defined(CINTERFACE)

    MIDL_INTERFACE("BE86E3FC-3CE3-4000-A879-E98C8BD70AE9")
    IExcelAuto : public IDispatch
    {
    };
    
#else 	/* C style interface */

    typedef struct IExcelAutoVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE *QueryInterface )( 
            IExcelAuto * This,
            /* [in] */ REFIID riid,
            /* [annotation][iid_is][out] */ 
            _COM_Outptr_  void **ppvObject);
        
        ULONG ( STDMETHODCALLTYPE *AddRef )( 
            IExcelAuto * This);
        
        ULONG ( STDMETHODCALLTYPE *Release )( 
            IExcelAuto * This);
        
        HRESULT ( STDMETHODCALLTYPE *GetTypeInfoCount )( 
            IExcelAuto * This,
            /* [out] */ UINT *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE *GetTypeInfo )( 
            IExcelAuto * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo **ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE *GetIDsOfNames )( 
            IExcelAuto * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR *rgszNames,
            /* [range][in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE *Invoke )( 
            IExcelAuto * This,
            /* [annotation][in] */ 
            _In_  DISPID dispIdMember,
            /* [annotation][in] */ 
            _In_  REFIID riid,
            /* [annotation][in] */ 
            _In_  LCID lcid,
            /* [annotation][in] */ 
            _In_  WORD wFlags,
            /* [annotation][out][in] */ 
            _In_  DISPPARAMS *pDispParams,
            /* [annotation][out] */ 
            _Out_opt_  VARIANT *pVarResult,
            /* [annotation][out] */ 
            _Out_opt_  EXCEPINFO *pExcepInfo,
            /* [annotation][out] */ 
            _Out_opt_  UINT *puArgErr);
        
        END_INTERFACE
    } IExcelAutoVtbl;

    interface IExcelAuto
    {
        CONST_VTBL struct IExcelAutoVtbl *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IExcelAuto_QueryInterface(This,riid,ppvObject)	\
    ( (This)->lpVtbl -> QueryInterface(This,riid,ppvObject) ) 

#define IExcelAuto_AddRef(This)	\
    ( (This)->lpVtbl -> AddRef(This) ) 

#define IExcelAuto_Release(This)	\
    ( (This)->lpVtbl -> Release(This) ) 


#define IExcelAuto_GetTypeInfoCount(This,pctinfo)	\
    ( (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo) ) 

#define IExcelAuto_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    ( (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo) ) 

#define IExcelAuto_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    ( (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId) ) 

#define IExcelAuto_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    ( (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr) ) 

#endif /* COBJMACROS */


#endif 	/* C style interface */


#endif 	/* __IExcelAuto_DISPINTERFACE_DEFINED__ */


DEFINE_GUID(CLSID_ExcelAuto,0xF947471F,0x0F5A,0x42E1,0x9D,0x62,0x21,0xF7,0x04,0xF7,0x57,0xC0);

#ifdef __cplusplus

class DECLSPEC_UUID("F947471F-0F5A-42E1-9D62-21F704F757C0")
ExcelAuto;
#endif
#endif /* __TPMS_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


