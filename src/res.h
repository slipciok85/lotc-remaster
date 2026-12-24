// Resource library (.rsc) reader and bitmap/audio decoders.
#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <map>
#include <list>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int16_t s16; typedef int32_t s32;
typedef s32 __attribute__((aligned(1),may_alias)) mem32; typedef s16 __attribute__((aligned(1),may_alias)) mem16;  // a value anywhere in script memory
constexpr u32 fourcc(char a,char b,char c,char d){return (u32)(u8)a|(u32)(u8)b<<8|(u32)(u8)c<<16|(u32)(u8)d<<24;}
constexpr u32 T_BMAP=fourcc('B','M','A','P'),T_ANIM=fourcc('A','N','I','M'),T_EVNT=fourcc('E','V','N','T'),T_SCRP=fourcc('S','C','R','P'),
 T_CTBL=fourcc('C','T','B','L'),T_STBL=fourcc('S','T','B','L'),T_WAVE=fourcc('W','A','V','E'),T_BUTN=fourcc('B','U','T','N'),T_STR=fourcc('S','T','R',' '),
 T_DTAB=fourcc('D','T','A','B'),T_WMAP=fourcc('W','M','A','P'),T_VARI=fourcc('V','A','R','I'),T_UFI1=fourcc('U','F','I','1');
static inline u16 rd16(const u8*p){return p[0]|p[1]<<8;}
static inline s16 rs16(const u8*p){return (s16)rd16(p);}
static inline u32 rd32(const u8*p){return p[0]|p[1]<<8|p[2]<<16|(u32)p[3]<<24;}
struct Blob{const u8*p=nullptr;u32 n=0;explicit operator bool()const{return p!=nullptr;}};
struct Lib{
  int id=0; std::string path; std::vector<u8> data;
  std::map<u32,std::vector<std::pair<u16,Blob>>> types;
  std::unordered_map<u64,Blob> index; std::list<std::vector<u8>> joined; // audio stored in pieces inside animation bundles
  bool load(const std::string&path,int id); Blob unbundle(Blob b);
  Blob get(u32 type,int rid)const{auto i=index.find((u64)type<<32|(u16)rid);return i==index.end()?Blob{}:i->second;}
};
// A decoded 8-bit bitmap, top-down rows.
struct Bitmap{int w=0,h=0;int type=0;u64 key=0;int cel=-1,low=-1,patch=-1,hole=-1,cut=-1,fade=0;/* sides that melt away: 1 left, 2 right; 4 mist all over *//* sides on which the picture was cut straight out of a painting (1 left, 2 right, 4 top, 8 bottom), 16: painted in dots like the backgrounds */std::vector<u8> px;};
typedef std::shared_ptr<Bitmap> BitmapP;
BitmapP decodeBitmap(Blob b);
int lzUnpack(const u8*s,u32 n,u8*o,u32 cap);
bool rleDecode(const u8*b,u32 n,u8*o,int w,int h);
std::vector<s16> decodeADP(Blob b,int&channels);   // 22050 Hz interleaved
std::string findNoCase(const std::string&base,const std::string&rel); // resolves path ignoring case; "" if missing
bool readFile(const std::string&p,std::vector<u8>&out);
