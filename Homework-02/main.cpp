#include <iostream>
#include <assert.h>

#include <opencv2/opencv.hpp>
#include <opencv2/core/hal/interface.h>

#pragma comment (lib, "opencv_world4120d.lib")

using namespace cv;

enum class Major
{
	Row, Colum
};

class BitStream
{
public:
	BitStream(size_t length);
	BitStream(const Mat& source, Major major = Major::Row);
	BitStream(const BitStream& src);
	virtual ~BitStream(void);

	bool operator==(const BitStream& rhs) const;
	void operator=(const BitStream& rhs);
	bool GetBit(size_t index) const;
	void WriteBit(size_t index, bool value);
	size_t GetByteSize(void) const;
	size_t GetBitLength(void) const;

	void CompressRLE(int runLength);
	void DecompressRLE(int runLength);

	void EncryptData(int key);
	void DecryptData(int key);

	void ChannelEncoding(int rate);
	void ChannelDecoding(int rate);

	void BSCChannel(double p);

	uchar* GetImageBuffer(void) const;
	void Show(const char* title) const;
	
private:
	size_t mByteSize;
	size_t mBitLength;
	unsigned char* mBuffer;
	int mRows;
	int mCols;
	Major mMajor;
};

int main(int argc, char** argv)
{
	std::cout << "Start" << std::endl;
	// load black and white image
	Mat img = imread("sample.png", IMREAD_GRAYSCALE);

	BitStream rowMajor(img);
	BitStream colMajor(img, Major::Colum);

	int runs[] = { 2, 4, 8, 16, 32 };

	for (size_t i = 0; i < 5; i++)
	{
		BitStream rowRLE(rowMajor);
		BitStream colRLE(colMajor);

		rowRLE.CompressRLE(runs[i]);
		colRLE.CompressRLE(runs[i]);

		std::cout << "row major " << runs[i] << "bits compression ratio " << (double)rowMajor.GetBitLength() / rowRLE.GetBitLength() << std::endl;
		std::cout << "col major " << runs[i] << "bits compression ratio " << (double)colMajor.GetBitLength() / colRLE.GetBitLength() << std::endl;
	}

	BitStream rowEncrypted(rowMajor);
	BitStream colEncrypted(colMajor);
	
	rowEncrypted.EncryptData(0x11477);
	colEncrypted.EncryptData(0x11477);

	rowEncrypted.Show("row encrypted");
	colEncrypted.Show("col encrypted");

	BitStream rowRepeatitionCode(rowMajor);
	BitStream colRepeatitionCode(colMajor);

	rowRepeatitionCode.ChannelEncoding(3);
	colRepeatitionCode.ChannelEncoding(3);

	double bsc_p[] = { 0.1, 0.05, 0.01 };
	BitStream rrc0_1(rowRepeatitionCode);
	BitStream crc0_1(colRepeatitionCode);
	BitStream rrc0_05(rowRepeatitionCode);
	BitStream crc0_05(colRepeatitionCode);
	BitStream rrc0_01(rowRepeatitionCode);
	BitStream crc0_01(colRepeatitionCode);

	rrc0_1.BSCChannel(0.1);
	rrc0_1.ChannelDecoding(3);
	rrc0_1.Show("row 0.1");

	rrc0_05.BSCChannel(0.05);
	rrc0_05.ChannelDecoding(3);
	rrc0_05.Show("row 0.05");

	rrc0_01.BSCChannel(0.01);
	rrc0_01.ChannelDecoding(3);
	rrc0_01.Show("row 0.01");

	crc0_1.BSCChannel(0.1);
	crc0_1.ChannelDecoding(3);
	crc0_1.Show("col 0.1");

	crc0_05.BSCChannel(0.05);
	crc0_05.ChannelDecoding(3);
	crc0_05.Show("col 0.05");

	crc0_01.BSCChannel(0.01);
	crc0_01.ChannelDecoding(3);
	crc0_01.Show("col 0.01");
	
	

	rowMajor.Show("source row");
	colMajor.Show("source col");
	
	waitKey();

	return 0;
}

BitStream::BitStream(size_t length) 
	: mBitLength(length)
	, mRows(0), mCols(0)
	, mMajor(Major::Row)
{
	mByteSize = mBitLength / 8 + !!(mBitLength & 7);
	mBuffer = new unsigned char[mByteSize];
	assert(mBuffer != nullptr);
	for (size_t i = 0; i < mByteSize; i++)
	{
		mBuffer[i] = 0;
	}
}

BitStream::BitStream(const Mat& source, Major major) 
	: mBitLength(source.cols* source.rows)
	, mMajor(major)
	, mRows(source.rows), mCols(source.cols)
{

	mByteSize = mBitLength / 8 + !!(mBitLength & 7);
	mBuffer = new unsigned char[mByteSize];
	assert(mBuffer != NULL);

	size_t index = 0;
	int bitPos = 8;
	unsigned char byte = 0;
	int bit;
	uchar pixel;
	if (major == Major::Row)
	{
		for (size_t i = 0; i < source.rows; ++i)
		{
			for (size_t j = 0; j < source.cols; ++j)
			{
				pixel = source.data[i * source.cols + j];
				assert(pixel == 0xff || pixel == 0 && "Gray pixel exist");

				if (pixel == 0xff) // black pixel
				{
					bit = 1;
				}
				else // white pixel
				{
					bit = 0;
				}
				--bitPos;
				byte = byte | (bit << bitPos);
				if (bitPos == 0)
				{
					mBuffer[index] = byte;
					++index;
					bitPos = 8;
					byte = 0;
				}
			}
		}
	}
	else
	{
		for (size_t i = 0; i < source.cols; ++i)
		{
			for (size_t j = 0; j < source.rows; ++j)
			{
				pixel = source.data[j * source.cols + i];
				assert(pixel == 0xff || pixel == 0 && "Gray pixel exist");

				if (pixel == 0xff) // black pixel
				{
					bit = 1;
				}
				else // white pixel
				{
					bit = 0;
				}
				--bitPos;
				byte = byte | (bit << bitPos);
				if (bitPos == 0)
				{
					mBuffer[index] = byte;
					++index;
					bitPos = 8;
					byte = 0;
				}
			}
		}
	}

	if (byte != 0)
	{
		mBuffer[index] = byte;
		++index;
	}
}



BitStream::BitStream(const BitStream& src) 
	: mByteSize(src.mByteSize), mBitLength(src.mBitLength)
	, mMajor(src.mMajor)
	, mRows(src.mRows), mCols(src.mCols)
{
	mBuffer = new unsigned char[mByteSize];
	assert(mBuffer != nullptr);
	for (size_t i = 0; i < mByteSize; i++)
	{
		mBuffer[i] = src.mBuffer[i];
	}
}

BitStream::~BitStream(void)
{
	delete[] mBuffer;
}

bool BitStream::operator==(const BitStream& rhs) const
{
	for (size_t i = 0; i < mByteSize && i < rhs.mByteSize; i++)
	{
		if (mBuffer[i] != rhs.mBuffer[i])
		{
			return false;
		}
	}
	return mByteSize == rhs.mByteSize;
}

void BitStream::operator=(const BitStream& rhs)
{
	delete[] mBuffer;
	mBuffer = new unsigned char[rhs.mByteSize];
	assert(mBuffer != nullptr);

	mByteSize = rhs.mByteSize;
	mBitLength = rhs.mBitLength;

	for (size_t i = 0; i < rhs.mByteSize; i++)
	{
		mBuffer[i] = rhs.mBuffer[i];
	}
}

bool BitStream::GetBit(size_t index) const
{
	assert(index < mBitLength);

	size_t location = index / 8;
	size_t bitpos = index & 7;

	unsigned char bit = mBuffer[location] & (0x80 >> bitpos);

	return !!bit;
}

void BitStream::WriteBit(size_t index, bool value)
{
	assert(index < mBitLength);

	size_t location = index / 8;
	size_t bitpos = index & 7;

	int bit = value * (0x80 >> bitpos);

	unsigned char byte = mBuffer[location];

	byte = byte & (0xff ^ (0x80 >> bitpos));
	byte = byte | bit;

	mBuffer[location] = byte;
}

size_t BitStream::GetByteSize(void) const
{
	return mByteSize;
}

size_t BitStream::GetBitLength(void) const
{
	return mBitLength;
}

void BitStream::CompressRLE(int runLength)
{
	size_t worstBitLength = mBitLength * (runLength + 1);
	size_t worstByteSize = worstBitLength / 8 + !!(worstBitLength & 7);;

	BitStream compressed(worstBitLength);

	size_t bitPos = 0;

	for (size_t i = 0; i < mBitLength;)
	{
		bool bit;
		size_t run = -1;

		do
		{
			bit = this->GetBit(i);
			++i;
			++run;
		} while (i < mBitLength && bit == this->GetBit(i) && run < (1 << runLength) - 1);

		compressed.WriteBit(bitPos, bit);
		++bitPos;

		// Write run-length
		for (size_t j = 0; j < runLength; ++j)
		{
			compressed.WriteBit(bitPos, (((1 << runLength - j) - 1) & run) >> runLength - j - 1);
			++bitPos;
		}
	}

	delete[] mBuffer;
	mBitLength = bitPos;
	mByteSize = mBitLength / 8 + !!(mBitLength & 7);
	mBuffer = new unsigned char[mByteSize];
	assert(mBuffer != nullptr);

	for (size_t i = 0; i < mByteSize; i++)
	{
		mBuffer[i] = compressed.mBuffer[i];
	}
}

void BitStream::DecompressRLE(int runLength)
{
	size_t maxLength = 256 * 256;
	BitStream decompress(maxLength);
	size_t bitPos = 0;
	bool value;
	unsigned int length;
	for (size_t i = 0; i < mBitLength;)
	{
		value = this->GetBit(i);
		++i;
		decompress.WriteBit(bitPos, value);
		++bitPos;
		length = 0;
		for (size_t j = 0; j < runLength; j++)
		{
			length = this->GetBit(i) | (length << 1);
			++i;
		}
		for (size_t j = 0; j < length; j++)
		{
			decompress.WriteBit(bitPos, value);
			++bitPos;
		}
	}
	delete[] mBuffer;
	mBitLength = bitPos;
	mByteSize = mBitLength / 8 + !!(mBitLength & 7);

	mBuffer = new unsigned char[mByteSize];
	assert(mBuffer != nullptr);

	for (size_t i = 0; i < mByteSize; i++)
	{
		mBuffer[i] = decompress.mBuffer[i];
	}
}

void BitStream::EncryptData(int key)
{
	unsigned char* keyPtr = (unsigned char*)&key;
	for (size_t i = 0; i < mByteSize; i++)
	{
		mBuffer[i] = mBuffer[i] ^ keyPtr[2 - i % 3];
	}
}

void BitStream::DecryptData(int key)
{
	this->EncryptData(key);
}

void BitStream::ChannelEncoding(int rate)
{
	BitStream repeatedCode(mBitLength * rate);

	for (size_t i = 0; i < mBitLength; i++)
	{
		for (size_t j = 0; j < rate; j++)
		{
			repeatedCode.WriteBit(rate * i + j, this->GetBit(i));
		}
	}

	unsigned char* bufferBak = mBuffer;
	mBitLength = repeatedCode.mBitLength;
	mByteSize = repeatedCode.mByteSize;
	mBuffer = repeatedCode.mBuffer;
	repeatedCode.mBuffer = bufferBak;
}

void BitStream::ChannelDecoding(int rate)
{
	BitStream code(mBitLength / rate);
	int count;
	for (size_t i = 0; i < code.mBitLength; i++)
	{
		count = 0;
		for (size_t j = 0; j < rate; j++)
		{
			count += this->GetBit(rate * i + j);
		}
		code.WriteBit(i, count > (double)rate / 2.0);
	}

	unsigned char* bufferBak = mBuffer;
	mBitLength = code.mBitLength;
	mByteSize = code.mByteSize;
	mBuffer = code.mBuffer;
	code.mBuffer = bufferBak;
}

void BitStream::BSCChannel(double p)
{
	srand(0);
	for (size_t i = 0; i < mBitLength; i++)
	{
		if ((double)rand() / 0x7fff < p)
		{
			WriteBit(i, !GetBit(i));
		}
	}
}

uchar* BitStream::GetImageBuffer(void) const
{
	uchar* res = new uchar[mRows * mCols];
	assert(res != nullptr);

	if (mMajor == Major::Row)
	{
		for (size_t i = 0; i < mRows; i++)
		{
			for (size_t j = 0; j < mCols; j++)
			{
				res[mCols * i + j] = GetBit(mCols * i + j) * 0xff;
			}
		}
	}
	else
	{
		for (size_t i = 0; i < mCols; i++)
		{
			for (size_t j = 0; j < mRows; j++)
			{
				res[mCols * j + i] = GetBit(mCols * i + j) * 0xff;
			}
		}
	}

	return res;
}

void BitStream::Show(const char* title) const
{
	uchar* buffer = GetImageBuffer();

	Mat out(mRows, mCols, CV_8UC1, buffer);

	imshow(title, out);

	out.release();
	delete[] buffer;
}
