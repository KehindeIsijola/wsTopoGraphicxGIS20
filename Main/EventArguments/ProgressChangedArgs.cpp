#include "ProgressChangedArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		ProgressChangedArgs::ProgressChangedArgs(int progressPercentage, Object ^userState) : ProgressChangedEventArgs(progressPercentage, userState)
		{

		}

		ProgressChangedArgs::ProgressChangedArgs(int progressPercentage, Object ^userState, String ^message) : ProgressChangedEventArgs(progressPercentage, userState)
		{
			_message = message;
		}

		ProgressChangedArgs::ProgressChangedArgs(int progressPercentage, Object ^userState, String ^message, String ^key) : ProgressChangedEventArgs(progressPercentage, userState)
		{
			_message = message;
			_key = key;
		}

		String ^ProgressChangedArgs::Key::get()
		{
			return _key;
		}

		void ProgressChangedArgs::Key::set(String ^value)
		{
			_key = value;
		}

		String ^ProgressChangedArgs::Message::get()
		{
			return _message;
		}

		void ProgressChangedArgs::Message::set(String ^value)
		{
			_message = value;
		}
	}
}
