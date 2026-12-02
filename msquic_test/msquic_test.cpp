#include "msquic_test.h"
#include <msquic.h>

using namespace std;

int main()
{
	const QUIC_API_TABLE* MsQuic = nullptr;
	QUIC_STATUS status = MsQuicOpen2(&MsQuic);
	if (QUIC_FAILED(status)) {
		cout << "MsQuicOpen2 failed: 0x" << hex << status << endl;
		return 1;
	}
	cout << "MsQuicOpen2 OK - msquic.dll loaded and working." << endl;
	MsQuicClose(MsQuic);
	return 0;
}