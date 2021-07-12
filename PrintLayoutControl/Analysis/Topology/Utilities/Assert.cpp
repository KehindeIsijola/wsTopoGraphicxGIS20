#include "Assert.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				Assert::Assert()
				{
				}

				void Assert::IsTrue(bool assertion)
				{
					IsTrue(assertion, nullptr);
				}

				void Assert::IsTrue(bool assertion, String ^message)
				{
					if (!assertion)
					{
						if (message == nullptr)
						{
							 throw gcnew AssertionFailedException();
						}
						else
						{
							throw gcnew AssertionFailedException(message);
						}
					}
				}

				void Assert::IsEquals(Object ^expectedValue, Object ^actualValue)
				{
					IsEquals(expectedValue, actualValue, nullptr);
				}

				void Assert::IsEquals(Object ^expectedValue, Object ^actualValue, String ^message)
				{
					if (!actualValue->Equals(expectedValue))
					{
						throw gcnew AssertionFailedException("Expected " + expectedValue + " but encountered " + actualValue + (message != nullptr ? ": " + message : String::Empty));
					}
				}

				void Assert::ShouldNeverReachHere()
				{
					ShouldNeverReachHere(nullptr);
				}

				void Assert::ShouldNeverReachHere(String ^message)
				{
					throw gcnew AssertionFailedException("Should never reach here" + (message != nullptr ? ": " + message : String::Empty));
				}
			}
		}
	}
}
