#include "RandomEM.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		bool RandomEM::NextBool(Random ^generator)
		{
			return (generator->Next(0, 1) == 1);
		}

		Color ^RandomEM::NextColor(Random ^generator)
		{
			return Color::FromArgb(generator->Next(0, 255), generator->Next(0, 255), generator->Next(0, 255));
		}

		float RandomEM::NextFloat(Random ^generator)
		{
			return safe_cast<float>(generator->NextDouble());
		}

		float RandomEM::NextFloat(Random ^generator, float extremeValue)
		{
			return TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator) * extremeValue;
		}

		float RandomEM::NextFloat(Random ^generator, float minimum, float maximum)
		{
			double dbl = generator->NextDouble();
			double spread = maximum - safe_cast<double>(minimum);
			return safe_cast<float>(dbl * spread + minimum);
		}

generic<typename T>
		T RandomEM::NextEnum(Random ^generator)
		{
			array<String^> ^names = Enum::GetNames(T::typeid);
			return Global::ParseEnum<T>(names[generator->Next(0, names->Length - 1)]);
		}

		array<bool> ^RandomEM::NextBoolArray(Random ^generator, int minLength, int maxLength)
		{
			int len = generator->Next(minLength, maxLength);
			array<bool> ^result = gcnew array<bool>(len);
			for (int i = 0; i < len; i++)
			{
				result[i] = (generator->Next(0, 1) == 1);
			}
			return result;
		}
	}
}
