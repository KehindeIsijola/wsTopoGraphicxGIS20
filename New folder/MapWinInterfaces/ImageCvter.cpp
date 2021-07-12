#include "ImageCvter.h"


namespace LegendControl
{

	ImageCvter::ImageCvter() : System::Windows::Forms::AxHost(L"59EE46BA-677D-4d20-BF10-8D8067CB8B33")
	{
	}

	System::Drawing::Image *ImageCvter::IPictureDispToImage(std::any image)
	{
		return System::Windows::Forms::AxHost::GetPictureFromIPicture(image);
	}
}
