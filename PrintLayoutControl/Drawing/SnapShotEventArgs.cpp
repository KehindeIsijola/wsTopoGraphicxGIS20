#include "SnapShotEventArgs.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		SnapShotEventArgs::SnapShotEventArgs(Bitmap ^inPicture)
		{
			_picture = inPicture;
		}

		Bitmap ^SnapShotEventArgs::Picture::get()
		{
			return _picture;
		}

		void SnapShotEventArgs::Picture::set(Bitmap ^value)
		{
			_picture = value;
		}
	}
}
