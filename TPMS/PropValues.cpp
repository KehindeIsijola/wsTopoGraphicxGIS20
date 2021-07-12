#include "stdafx.h"
#include "PropValues.h"

CPropertyValues::CPropertyValues()
	{
		PropType = 0;//p_header;
		Name = _T("Name");
		Value = _T("Value");
		Description = _T("Description");
        hasOptions = false;
        if(hasOptions)
            Options->Add(_T("None"));
	}
/*
	void CPropertyValues::Save()
	{
		theApp.WriteInt(_T("PropType"), PropType);
		theApp.WriteString (_T("Name"), Name);
		theApp.WriteString (_T("Value"), Value);
		theApp.WriteString (_T("Description"), Description);
		theApp.WriteInt (_T("OptionSize"), Options.GetSize());
		for(int i = 0; i < Options.GetSize(); i++)
			theApp.WriteString (_T("Option"), Options[i]);

	}
	void CPropertyValues::Load()
	{
		PropType = theApp.GetInt(_T("PropType"));
		Name =  theApp.GetString(_T("Name"));
		Value = theApp.GetString(_T("Value"));
		Description = theApp.GetString (_T("Description"));
		int N = theApp.GetInt(_T("OptionSize"));
		for(int i = 0; i < N; i++)
			Options.Add(theApp.GetString(_T("Option")));

	}
	*/
	BOOL CPropertyValues::operator==( CPropertyValues& src )
	{
		if(PropType != src.PropType)
			return false; 
        if(hasOptions != src.hasOptions)
            return false;
		if(Name != src.Name)
			return false; 
		if(Value != src.Value)
			return false; 
		if(Description != src.Description)
			return false; 
		if(Options->GetSize() != src.Options->GetSize())
			return false; 
		if(src.Options->GetSize() == 0)
			return false; 
		for(int n = 0; n <  src.Options->GetSize(); n++)
            if(Options->GetAt(n) != src.Options->GetAt(n) )
				return false; 

			return true;  
	}
	CPropertyValues& CPropertyValues::operator=( CPropertyValues& src )
	{
		this->Name = src.Name; 
		this->Value = src.Value; 
		this->Description = src.Description;
        this->hasOptions = src.hasOptions;
        this->Options = src.Options; 

		return *this;  
	}
	CPropertyValues::~CPropertyValues()
	{
		delete this;
	}

