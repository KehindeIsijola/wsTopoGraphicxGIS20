#include "ShapefileException.h"

using namespace System;
using namespace System::Runtime::Serialization;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{

				ShapefileException::ShapefileException() : ApplicationException()
				{
				}

				ShapefileException::ShapefileException(String ^message) : ApplicationException(message)
				{
				}

				ShapefileException::ShapefileException(SerializationInfo ^info, StreamingContext context) : ApplicationException(info, context)
				{
				}

				ShapefileException::ShapefileException(String ^message, Exception ^innerException) : ApplicationException(message, innerException)
				{
				}
			}
		}
	}
}
