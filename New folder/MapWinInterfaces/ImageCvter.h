#pragma once

#include <any>


namespace LegendControl
{

	class ImageCvter : public System::Windows::Forms::AxHost
	{

	public:
		ImageCvter();

		System::Drawing::Image *IPictureDispToImage(std::any image);
	};
}
