#pragma once


#ifdef TPMS_IMPL
   #define CLASS_DECL_TPMS __declspec(dllexport)
#else
   #define CLASS_DECL_TPMS __declspec(dllimport)
#endif

class  CLASS_DECL_TPMS CPropertyValues : public CObject
{
public:	
	CPropertyValues();

	int PropType; 
	CString Name;
	CString Value;
	CString Description;
    bool hasOptions;
	CStringArray* Options; 

//	void Load ();
//	void Save ();
	BOOL operator==(CPropertyValues& src);
	CPropertyValues& operator=(CPropertyValues& src);
	virtual ~CPropertyValues();

};
typedef CTypedPtrArray<CObArray,CPropertyValues*> CPropValueArray;
