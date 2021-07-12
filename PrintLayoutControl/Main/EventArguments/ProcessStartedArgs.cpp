#include "ProcessStartedArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		ProcessStartedArgs::ProcessStartedArgs()
		{
			_name = "Unspecified";
			_ParameterNames = gcnew List<String^>();
			_ParameterValues = gcnew List<String^>();

		}

		ProcessStartedArgs::ProcessStartedArgs(String ^name)
		{
			_name = name;
			_ParameterNames = gcnew List<String^>();
			_ParameterValues = gcnew List<String^>();
		}

		ProcessStartedArgs::ProcessStartedArgs(String ^name, List<String^> ^parameterNames, List<String^> ^parameterValues)
		{
			_name = name;
			_ParameterNames = parameterNames;
			_ParameterValues = parameterValues;
		}

		String ^ProcessStartedArgs::Name::get()
		{
			return _name;
		}

		void ProcessStartedArgs::Name::set(String ^value)
		{
			_name = value;
		}

		List<String^> ^ProcessStartedArgs::ParameterNames::get()
		{
			return _ParameterNames;
		}

		void ProcessStartedArgs::ParameterNames::set(List<String^> ^value)
		{
			_ParameterNames = value;
		}

		List<String^> ^ProcessStartedArgs::ParameterValues::get()
		{
			return _ParameterValues;
		}

		void ProcessStartedArgs::ParameterValues::set(List<String^> ^value)
		{
			_ParameterValues = value;
		}
	}
}
