#include "ProcessCompletedArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		ProcessCompletedArgs::ProcessCompletedArgs(Object ^userState) : AsyncCompletedEventArgs(nullptr, false, userState)
		{
			_time = DateTime::Now;
			_name = "Unspecified";



		}

		ProcessCompletedArgs::ProcessCompletedArgs(Object ^userState, String ^name) : AsyncCompletedEventArgs(nullptr, false, userState)
		{
			_time = DateTime::Now;
			_name = name;

		}

		ProcessCompletedArgs::ProcessCompletedArgs(Object ^userState, String ^name, bool cancelled) : AsyncCompletedEventArgs(nullptr, cancelled, userState)
		{
			_time = DateTime::Now;
			_name = name;

		}

		ProcessCompletedArgs::ProcessCompletedArgs(Object ^userState, String ^name, Object ^result) : AsyncCompletedEventArgs(nullptr, false, userState)
		{
			_time = DateTime::Now;
			_name = name;
			_result = result;
		}

		ProcessCompletedArgs::ProcessCompletedArgs(Object ^userState, String ^name, Exception ^error) : AsyncCompletedEventArgs(error, false, userState)
		{
			_name = name;

		}

		String ^ProcessCompletedArgs::Name::get()
		{
			return _name;
		}

		void ProcessCompletedArgs::Name::set(String ^value)
		{
			_name = value;
		}

		Object ^ProcessCompletedArgs::Result::get()
		{
			// Test to see if this operation failed or was cancelled, this will rase the appropriate exception.
			RaiseExceptionIfNecessary();

			return _result;
		}

		void ProcessCompletedArgs::Result::set(Object ^value)
		{
			_result = value;
		}

		bool ProcessCompletedArgs::ResultIsValid::get()
		{
			return _resultIsValid;
		}

		void ProcessCompletedArgs::ResultIsValid::set(bool value)
		{
			_resultIsValid = value;
		}

		DateTime ProcessCompletedArgs::Time::get()
		{
			return _time;
		}

		void ProcessCompletedArgs::Time::set(DateTime value)
		{
			_time = value;
		}
	}
}
