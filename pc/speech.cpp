// Decodes the game's sound effects. They are in a speech format made for phones: QCELP at 13 kilobits per second.
// Written from its public standard, TIA/EIA/IS-733. The numbers in brackets are the standard's sections.

#include "speech.h"

#include <math.h>
#include <string.h>

const int FRAME_SAMPLES = 160;
const int FRAME_BYTES = 34;
const int QUARTER = 40;
const int SIXTEENTH = 10;
const int ORDER = 10;
const int LONGEST_LAG = 150;
const float PI = 3.14159265f;

namespace {

// What a frame holds, and the order its bits come in [2.4.7.1].
enum Field {
  SPECTRUM = 0,
  LAG = 5,
  HALF_LAG = 9,
  PITCH_GAIN = 13,
  SHAPE = 17,
  GAIN = 33,
  SIGN = 49,
  UNUSED = 65,
  FIELD_COUNT
};

struct Part {
  unsigned char field;
  unsigned char lowest_bit;
  unsigned char bit_count;
};

static const Part parts[] = {
    {SPECTRUM + 2, 0, 3},   {SPECTRUM + 1, 0, 7},   {SPECTRUM, 0, 6},     {SPECTRUM + 4, 0, 6}, {SPECTRUM + 3, 0, 6},
    {SPECTRUM + 2, 3, 4},   {SIGN, 0, 1},           {GAIN, 0, 4},         {HALF_LAG, 0, 1},     {LAG, 0, 7},
    {PITCH_GAIN, 0, 3},     {SHAPE + 1, 0, 4},      {SIGN + 1, 0, 1},     {GAIN + 1, 0, 4},     {SHAPE, 0, 7},
    {GAIN + 3, 0, 1},       {SHAPE + 2, 0, 7},      {SIGN + 2, 0, 1},     {GAIN + 2, 0, 4},     {SHAPE + 1, 4, 3},
    {LAG + 1, 0, 3},        {PITCH_GAIN + 1, 0, 3}, {SHAPE + 3, 0, 7},    {SIGN + 3, 0, 1},     {GAIN + 3, 1, 2},
    {SHAPE + 4, 0, 6},      {SIGN + 4, 0, 1},       {GAIN + 4, 0, 4},     {HALF_LAG + 1, 0, 1}, {LAG + 1, 3, 4},
    {GAIN + 6, 0, 3},       {SHAPE + 5, 0, 7},      {SIGN + 5, 0, 1},     {GAIN + 5, 0, 4},     {SHAPE + 4, 6, 1},
    {SHAPE + 7, 0, 3},      {SIGN + 7, 0, 1},       {GAIN + 7, 0, 3},     {SHAPE + 6, 0, 7},    {SIGN + 6, 0, 1},
    {GAIN + 6, 3, 1},       {GAIN + 8, 0, 1},       {HALF_LAG + 2, 0, 1}, {LAG + 2, 0, 7},      {PITCH_GAIN + 2, 0, 3},
    {SHAPE + 7, 3, 4},      {SIGN + 9, 0, 1},       {GAIN + 9, 0, 4},     {SHAPE + 8, 0, 7},    {SIGN + 8, 0, 1},
    {GAIN + 8, 1, 3},       {SHAPE + 10, 0, 4},     {SIGN + 10, 0, 1},    {GAIN + 10, 0, 4},    {SHAPE + 9, 0, 7},
    {PITCH_GAIN + 3, 0, 2}, {SHAPE + 11, 0, 7},     {SIGN + 11, 0, 1},    {GAIN + 11, 0, 3},    {SHAPE + 10, 4, 3},
    {SHAPE + 12, 0, 2},     {SIGN + 12, 0, 1},      {GAIN + 12, 0, 4},    {HALF_LAG + 3, 0, 1}, {LAG + 3, 0, 7},
    {PITCH_GAIN + 3, 2, 1}, {SHAPE + 13, 0, 6},     {SIGN + 13, 0, 1},    {GAIN + 13, 0, 4},    {SHAPE + 12, 2, 5},
    {GAIN + 15, 0, 3},      {SHAPE + 14, 0, 7},     {SIGN + 14, 0, 1},    {GAIN + 14, 0, 4},    {SHAPE + 13, 6, 1},
    {UNUSED, 0, 1},         {UNUSED, 0, 1},         {SHAPE + 15, 0, 7},   {SIGN + 15, 0, 1}};

// The steps between spectral lines [2.4.3.2.6.3].
static const float spectrum_1[64][2] = {
    {0.0327f, 0.0118f}, {0.0919f, 0.0111f}, {0.0427f, 0.0440f}, {0.1327f, 0.0185f}, {0.0469f, 0.0050f},
    {0.1272f, 0.0091f}, {0.0892f, 0.0059f}, {0.1771f, 0.0193f}, {0.0222f, 0.0158f}, {0.1100f, 0.0127f},
    {0.0827f, 0.0055f}, {0.0978f, 0.0791f}, {0.0665f, 0.0047f}, {0.0700f, 0.1401f}, {0.0670f, 0.0859f},
    {0.1913f, 0.1048f}, {0.0471f, 0.0215f}, {0.1046f, 0.0125f}, {0.0645f, 0.0298f}, {0.1599f, 0.0160f},
    {0.0593f, 0.0039f}, {0.1187f, 0.0462f}, {0.0749f, 0.0341f}, {0.1520f, 0.0511f}, {0.0290f, 0.0792f},
    {0.0909f, 0.0362f}, {0.0753f, 0.0081f}, {0.1111f, 0.1058f}, {0.0519f, 0.0253f}, {0.0828f, 0.0839f},
    {0.0685f, 0.0541f}, {0.1421f, 0.1258f}, {0.0386f, 0.0130f}, {0.0962f, 0.0119f}, {0.0542f, 0.0387f},
    {0.1431f, 0.0185f}, {0.0526f, 0.0051f}, {0.1175f, 0.0260f}, {0.0831f, 0.0167f}, {0.1728f, 0.0510f},
    {0.0273f, 0.0437f}, {0.1172f, 0.0113f}, {0.0771f, 0.0144f}, {0.1122f, 0.0751f}, {0.0619f, 0.0119f},
    {0.0492f, 0.1276f}, {0.0658f, 0.0695f}, {0.1882f, 0.0615f}, {0.0415f, 0.0200f}, {0.1018f, 0.0088f},
    {0.0681f, 0.0339f}, {0.1436f, 0.0325f}, {0.0555f, 0.0122f}, {0.1042f, 0.0485f}, {0.0826f, 0.0345f},
    {0.1374f, 0.0743f}, {0.0383f, 0.1018f}, {0.1005f, 0.0358f}, {0.0704f, 0.0086f}, {0.1301f, 0.0586f},
    {0.0597f, 0.0241f}, {0.0832f, 0.0621f}, {0.0555f, 0.0573f}, {0.1504f, 0.0839f}};
static const float spectrum_2[128][2] = {
    {0.0255f, 0.0293f}, {0.0904f, 0.0219f}, {0.0151f, 0.1211f}, {0.1447f, 0.0498f}, {0.0470f, 0.0253f},
    {0.1559f, 0.0177f}, {0.1547f, 0.0994f}, {0.2394f, 0.0242f}, {0.0091f, 0.0813f}, {0.0857f, 0.0590f},
    {0.0934f, 0.1326f}, {0.1889f, 0.0282f}, {0.0813f, 0.0472f}, {0.1057f, 0.1494f}, {0.0450f, 0.3315f},
    {0.2163f, 0.1895f}, {0.0538f, 0.0532f}, {0.1399f, 0.0218f}, {0.0146f, 0.1552f}, {0.1755f, 0.0626f},
    {0.0822f, 0.0202f}, {0.1299f, 0.0663f}, {0.0706f, 0.1732f}, {0.2656f, 0.0401f}, {0.0418f, 0.0745f},
    {0.0762f, 0.1038f}, {0.0583f, 0.1748f}, {0.1746f, 0.1285f}, {0.0527f, 0.1169f}, {0.1314f, 0.0830f},
    {0.0556f, 0.2116f}, {0.1073f, 0.2321f}, {0.0297f, 0.0570f}, {0.0981f, 0.0403f}, {0.0468f, 0.1103f},
    {0.1740f, 0.0243f}, {0.0725f, 0.0179f}, {0.1255f, 0.0474f}, {0.1374f, 0.1362f}, {0.1922f, 0.0912f},
    {0.0285f, 0.0947f}, {0.0930f, 0.0700f}, {0.0593f, 0.1372f}, {0.1909f, 0.0576f}, {0.0588f, 0.0916f},
    {0.1110f, 0.1116f}, {0.0224f, 0.2719f}, {0.1633f, 0.2220f}, {0.0402f, 0.0520f}, {0.1061f, 0.0448f},
    {0.0402f, 0.1352f}, {0.1499f, 0.0775f}, {0.0664f, 0.0589f}, {0.1081f, 0.0727f}, {0.0801f, 0.2206f},
    {0.2165f, 0.1157f}, {0.0566f, 0.0802f}, {0.0911f, 0.1116f}, {0.0306f, 0.1703f}, {0.1792f, 0.0836f},
    {0.0655f, 0.0999f}, {0.1061f, 0.1038f}, {0.0298f, 0.2089f}, {0.1110f, 0.1753f}, {0.0361f, 0.0311f},
    {0.0970f, 0.0239f}, {0.0265f, 0.1231f}, {0.1495f, 0.0573f}, {0.0566f, 0.0262f}, {0.1569f, 0.0293f},
    {0.1341f, 0.1144f}, {0.2271f, 0.0544f}, {0.0214f, 0.0877f}, {0.0847f, 0.0719f}, {0.0794f, 0.1384f},
    {0.2067f, 0.0274f}, {0.0703f, 0.0688f}, {0.1099f, 0.1306f}, {0.0391f, 0.2947f}, {0.2024f, 0.1670f},
    {0.0471f, 0.0525f}, {0.1245f, 0.0290f}, {0.0264f, 0.1557f}, {0.1568f, 0.0807f}, {0.0718f, 0.0399f},
    {0.1193f, 0.0685f}, {0.0883f, 0.1594f}, {0.2729f, 0.0764f}, {0.0500f, 0.0754f}, {0.0809f, 0.1108f},
    {0.0541f, 0.1648f}, {0.1523f, 0.1385f}, {0.0614f, 0.1196f}, {0.1209f, 0.0847f}, {0.0345f, 0.2242f},
    {0.1442f, 0.1747f}, {0.0199f, 0.0560f}, {0.1092f, 0.0194f}, {0.0349f, 0.1253f}, {0.1653f, 0.0507f},
    {0.0625f, 0.0354f}, {0.1376f, 0.0431f}, {0.1187f, 0.1465f}, {0.2164f, 0.0872f}, {0.0360f, 0.0974f},
    {0.1008f, 0.0698f}, {0.0704f, 0.1346f}, {0.2114f, 0.0452f}, {0.0720f, 0.0816f}, {0.1240f, 0.1089f},
    {0.0439f, 0.2475f}, {0.1498f, 0.2040f}, {0.0336f, 0.0718f}, {0.1213f, 0.0187f}, {0.0451f, 0.1450f},
    {0.1368f, 0.0885f}, {0.0592f, 0.0578f}, {0.1131f, 0.0531f}, {0.0861f, 0.1855f}, {0.1764f, 0.1500f},
    {0.0444f, 0.0970f}, {0.0935f, 0.0903f}, {0.0424f, 0.1687f}, {0.1633f, 0.1102f}, {0.0793f, 0.0897f},
    {0.1060f, 0.0897f}, {0.0185f, 0.2011f}, {0.1205f, 0.1855f}};
static const float spectrum_3[128][2] = {
    {0.0255f, 0.0283f}, {0.1296f, 0.0355f}, {0.0543f, 0.0343f}, {0.2073f, 0.0274f}, {0.0204f, 0.1099f},
    {0.1562f, 0.0523f}, {0.1388f, 0.0161f}, {0.2784f, 0.0274f}, {0.0112f, 0.0849f}, {0.1870f, 0.0175f},
    {0.1189f, 0.0160f}, {0.1490f, 0.1088f}, {0.0969f, 0.1115f}, {0.0659f, 0.3322f}, {0.1158f, 0.1073f},
    {0.3183f, 0.1363f}, {0.0517f, 0.0223f}, {0.1740f, 0.0223f}, {0.0704f, 0.0387f}, {0.2637f, 0.0234f},
    {0.0692f, 0.1005f}, {0.1287f, 0.1610f}, {0.0952f, 0.0532f}, {0.2393f, 0.0646f}, {0.0490f, 0.0552f},
    {0.1619f, 0.0657f}, {0.0845f, 0.0670f}, {0.1784f, 0.2280f}, {0.0191f, 0.1775f}, {0.0272f, 0.2868f},
    {0.0942f, 0.0952f}, {0.2628f, 0.1479f}, {0.0278f, 0.0579f}, {0.1565f, 0.0218f}, {0.0814f, 0.0180f},
    {0.2379f, 0.0187f}, {0.0276f, 0.1444f}, {0.1199f, 0.1223f}, {0.1200f, 0.0349f}, {0.3009f, 0.0307f},
    {0.0312f, 0.0844f}, {0.1898f, 0.0306f}, {0.0863f, 0.0470f}, {0.1685f, 0.1241f}, {0.0513f, 0.1727f},
    {0.0711f, 0.2233f}, {0.1085f, 0.0864f}, {0.3398f, 0.0527f}, {0.0414f, 0.0440f}, {0.1356f, 0.0612f},
    {0.0964f, 0.0147f}, {0.2173f, 0.0738f}, {0.0465f, 0.1292f}, {0.0877f, 0.1749f}, {0.1104f, 0.0689f},
    {0.2105f, 0.1311f}, {0.0580f, 0.0864f}, {0.1895f, 0.0752f}, {0.0652f, 0.0609f}, {0.1485f, 0.1699f},
    {0.0514f, 0.1400f}, {0.0386f, 0.2131f}, {0.0933f, 0.0798f}, {0.2473f, 0.0986f}, {0.0334f, 0.0360f},
    {0.1375f, 0.0398f}, {0.0621f, 0.0276f}, {0.2183f, 0.0280f}, {0.0311f, 0.1114f}, {0.1382f, 0.0807f},
    {0.1284f, 0.0175f}, {0.2605f, 0.0636f}, {0.0230f, 0.0816f}, {0.1739f, 0.0408f}, {0.1074f, 0.0176f},
    {0.1619f, 0.1120f}, {0.0784f, 0.1371f}, {0.0448f, 0.3050f}, {0.1189f, 0.0880f}, {0.3039f, 0.1165f},
    {0.0424f, 0.0241f}, {0.1672f, 0.0186f}, {0.0815f, 0.0333f}, {0.2432f, 0.0324f}, {0.0584f, 0.1029f},
    {0.1137f, 0.1546f}, {0.1015f, 0.0585f}, {0.2198f, 0.0995f}, {0.0574f, 0.0581f}, {0.1746f, 0.0647f},
    {0.0733f, 0.0740f}, {0.1938f, 0.1737f}, {0.0347f, 0.1710f}, {0.0373f, 0.2429f}, {0.0787f, 0.1061f},
    {0.2439f, 0.1438f}, {0.0185f, 0.0536f}, {0.1489f, 0.0178f}, {0.0703f, 0.0216f}, {0.2178f, 0.0482f},
    {0.0154f, 0.1421f}, {0.1414f, 0.0994f}, {0.1103f, 0.0352f}, {0.3072f, 0.0473f}, {0.0408f, 0.0819f},
    {0.2055f, 0.0168f}, {0.0998f, 0.0354f}, {0.1917f, 0.1140f}, {0.0665f, 0.1799f}, {0.0993f, 0.2213f},
    {0.1234f, 0.0631f}, {0.3003f, 0.0762f}, {0.0373f, 0.0620f}, {0.1518f, 0.0425f}, {0.0913f, 0.0300f},
    {0.1966f, 0.0836f}, {0.0402f, 0.1185f}, {0.0948f, 0.1385f}, {0.1121f, 0.0555f}, {0.1802f, 0.1509f},
    {0.0474f, 0.0886f}, {0.1888f, 0.0610f}, {0.0739f, 0.0585f}, {0.1231f, 0.2379f}, {0.0661f, 0.1335f},
    {0.0205f, 0.2211f}, {0.0823f, 0.0822f}, {0.2480f, 0.1179f}};
static const float spectrum_4[64][2] = {
    {0.0348f, 0.0311f}, {0.0812f, 0.1145f}, {0.0552f, 0.0461f}, {0.1826f, 0.0263f}, {0.0601f, 0.0675f},
    {0.1730f, 0.0172f}, {0.1523f, 0.0193f}, {0.2449f, 0.0277f}, {0.0334f, 0.0668f}, {0.0805f, 0.1441f},
    {0.1319f, 0.0207f}, {0.1684f, 0.0910f}, {0.0582f, 0.1318f}, {0.1403f, 0.1098f}, {0.0979f, 0.0832f},
    {0.2700f, 0.1359f}, {0.0624f, 0.0228f}, {0.1292f, 0.0979f}, {0.0800f, 0.0195f}, {0.2226f, 0.0285f},
    {0.0730f, 0.0862f}, {0.1537f, 0.0601f}, {0.1115f, 0.0509f}, {0.2720f, 0.0354f}, {0.0218f, 0.1167f},
    {0.1212f, 0.1538f}, {0.1074f, 0.0247f}, {0.1674f, 0.1710f}, {0.0322f, 0.2142f}, {0.1263f, 0.0777f},
    {0.0981f, 0.0556f}, {0.2119f, 0.1710f}, {0.0193f, 0.0596f}, {0.1035f, 0.0957f}, {0.0694f, 0.0397f},
    {0.1997f, 0.0253f}, {0.0743f, 0.0603f}, {0.1584f, 0.0321f}, {0.1346f, 0.0346f}, {0.2221f, 0.0708f},
    {0.0451f, 0.0732f}, {0.1040f, 0.1415f}, {0.1184f, 0.0230f}, {0.1853f, 0.0919f}, {0.0310f, 0.1661f},
    {0.1625f, 0.0706f}, {0.0856f, 0.0843f}, {0.2902f, 0.0702f}, {0.0467f, 0.0348f}, {0.1108f, 0.1048f},
    {0.0859f, 0.0306f}, {0.1964f, 0.0463f}, {0.0560f, 0.1013f}, {0.1425f, 0.0533f}, {0.1142f, 0.0634f},
    {0.2391f, 0.0879f}, {0.0397f, 0.1084f}, {0.1345f, 0.1700f}, {0.0976f, 0.0248f}, {0.1887f, 0.1189f},
    {0.0644f, 0.2087f}, {0.1262f, 0.0603f}, {0.0877f, 0.0550f}, {0.2203f, 0.1307f}};
static const float spectrum_5[64][2] = {
    {0.0360f, 0.0222f}, {0.0820f, 0.1097f}, {0.0601f, 0.0319f}, {0.1656f, 0.0198f}, {0.0604f, 0.0513f},
    {0.1552f, 0.0141f}, {0.1391f, 0.0155f}, {0.2474f, 0.0261f}, {0.0269f, 0.0785f}, {0.1463f, 0.0646f},
    {0.1123f, 0.0191f}, {0.2015f, 0.0223f}, {0.0785f, 0.0844f}, {0.1202f, 0.1011f}, {0.0980f, 0.0807f},
    {0.3014f, 0.0793f}, {0.0570f, 0.0180f}, {0.1135f, 0.1382f}, {0.0778f, 0.0256f}, {0.1901f, 0.0179f},
    {0.0807f, 0.0622f}, {0.1461f, 0.0458f}, {0.1231f, 0.0178f}, {0.2028f, 0.0821f}, {0.0387f, 0.0927f},
    {0.1496f, 0.1004f}, {0.0888f, 0.0392f}, {0.2246f, 0.0341f}, {0.0295f, 0.1462f}, {0.1156f, 0.0694f},
    {0.1022f, 0.0473f}, {0.2226f, 0.1364f}, {0.0210f, 0.0478f}, {0.1029f, 0.1020f}, {0.0722f, 0.0181f},
    {0.1730f, 0.0251f}, {0.0730f, 0.0488f}, {0.1465f, 0.0293f}, {0.1303f, 0.0326f}, {0.2595f, 0.0387f},
    {0.0458f, 0.0584f}, {0.1569f, 0.0742f}, {0.1029f, 0.0173f}, {0.1910f, 0.0495f}, {0.0605f, 0.1159f},
    {0.1268f, 0.0719f}, {0.0973f, 0.0646f}, {0.2872f, 0.0428f}, {0.0443f, 0.0334f}, {0.0835f, 0.1465f},
    {0.0912f, 0.0138f}, {0.1716f, 0.0442f}, {0.0620f, 0.0778f}, {0.1316f, 0.0450f}, {0.1186f, 0.0335f},
    {0.1446f, 0.1665f}, {0.0486f, 0.1050f}, {0.1675f, 0.1019f}, {0.0880f, 0.0278f}, {0.2214f, 0.0202f},
    {0.0539f, 0.1564f}, {0.1142f, 0.0533f}, {0.0984f, 0.0391f}, {0.2130f, 0.1089f}};
static const float (*const spectrum_tables[5])[2] = {spectrum_1, spectrum_2, spectrum_3, spectrum_4, spectrum_5};

// The sound that everything is made from [2.4.6.1].
static const float shapes[128] = {
    0.10f,  -0.65f, -0.59f, 0.12f,  1.10f,  0.34f,  -1.34f, 1.57f,  1.04f,  -0.84f, -0.34f, -1.15f, 0.23f,
    -1.01f, 0.03f,  0.45f,  -1.01f, -0.16f, -0.59f, 0.28f,  -0.45f, 1.34f,  -0.67f, 0.22f,  0.61f,  -0.29f,
    2.26f,  -0.26f, -0.55f, -1.79f, 1.57f,  -0.51f, -2.20f, -0.93f, -0.37f, 0.60f,  1.18f,  0.74f,  -0.48f,
    -0.95f, -1.81f, 1.11f,  0.36f,  -0.52f, -2.15f, 0.78f,  -1.12f, 0.39f,  -0.17f, -0.47f, -2.23f, 0.19f,
    0.12f,  -0.98f, -1.42f, 1.30f,  0.54f,  -1.27f, 0.21f,  -0.12f, 0.39f,  -0.48f, 0.12f,  1.28f,  0.06f,
    -1.67f, 0.82f,  -1.02f, -0.79f, 0.55f,  -0.44f, 0.48f,  -0.20f, -0.53f, 0.08f,  -0.61f, 0.11f,  -0.70f,
    -1.57f, -1.68f, 0.20f,  -0.56f, -0.74f, 0.78f,  0.33f,  -0.63f, -1.73f, -0.02f, -0.75f, -0.53f, -1.46f,
    0.77f,  0.66f,  -0.29f, 0.09f,  -0.75f, 0.65f,  1.19f,  -0.43f, 0.76f,  2.33f,  0.98f,  1.25f,  -1.56f,
    -0.27f, 0.78f,  -0.09f, 1.70f,  1.76f,  1.43f,  -1.48f, -0.07f, 0.27f,  -1.36f, 0.05f,  0.27f,  0.18f,
    1.39f,  2.04f,  0.07f,  -1.84f, -1.97f, 0.52f,  -0.03f, 0.78f,  -1.89f, 0.08f,  -0.65f};

// A filter that repeats what came one pitch period earlier [2.4.5.2].
struct PitchFilter {
  float past[LONGEST_LAG + QUARTER];

  void Run(const float *input, float *output, int lag, bool is_half, float gain) {
    float *current = past + LONGEST_LAG;
    for (int n = 0; n < QUARTER; n++) {
      float repeated = 0;
      if (gain != 0 && !is_half) {
        repeated = current[n - lag];
      } else if (gain != 0) {
        for (int i = -4; i < 4; i++) {
          float x = PI * (i + 0.5f);
          repeated += sinf(x) / x * (0.5f + 0.46f * cosf(x / 4)) * current[n + i - lag];
        }
      }
      output[n] = current[n] = input[n] + gain * repeated;
    }
    memmove(past, past + QUARTER, LONGEST_LAG * sizeof(float));
  }
};

class SpeechDecoder {
public:
  SpeechDecoder() : SpeechDecoder(0) {
    for (int i = 0; i < ORDER; i++) {
      lines[i] = (i + 1) / 11.0f;
    }
    loudness = 1;
  }
  void DecodeFrame(const unsigned char *data, short *output);

private:
  explicit SpeechDecoder(int) { memset(this, 0, sizeof(*this)); }
  void ReadSpectrum(const int *fields, float *new_lines);
  float ReadGain(int index, int code);

  float lines[ORDER];
  int gains[3];
  PitchFilter pitch;
  PitchFilter pitch_again;
  float speech[ORDER];
  float smoothed[ORDER];
  float tilt;
  float loudness;
};

static float Energy(const float *samples) {
  float total = 0;
  for (int n = 0; n < QUARTER; n++) {
    total += samples[n] * samples[n];
  }
  return total;
}

void SpeechDecoder::ReadSpectrum(const int *fields, float *new_lines) {
  float line = 0;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 2; j++) {
      line += spectrum_tables[i][fields[SPECTRUM + i]][j];
      new_lines[i * 2 + j] = line;
    }
  }
}

// Turns spectral lines into the filter of the voice [2.4.3.3.5].
static void LinesToFilter(const float *lines, float *filter) {
  float sums[2][ORDER + 3] = {{1, 1}, {1, -1}};
  for (int i = 0; i < ORDER; i++) {
    float *sum = sums[i & 1];
    float middle = -2 * cosf(PI * lines[i]);
    for (int k = ORDER + 1; k > 0; k--) {
      sum[k] += middle * sum[k - 1] + (k > 1 ? sum[k - 2] : 0);
    }
  }
  float spread = 1;
  for (int i = 1; i <= ORDER; i++) {
    spread *= 0.9883f;
    filter[i - 1] = -(sums[0][i] + sums[1][i]) / 2 * spread;
  }
}

// Every fourth gain is told as a change from the three before it [2.4.6.2.1].
float SpeechDecoder::ReadGain(int index, int code) {
  int gain = code * 4;
  if (index % 4 == 3) {
    int average = (gains[0] + gains[1] + gains[2]) / 3;
    average = average < 6 ? 6 : average > 38 ? 38 : average;
    gain = average + code * 4 - 6;
  }
  gains[0] = gains[1];
  gains[1] = gains[2];
  gains[2] = gain;
  return powf(10, gain / 20.0f);
}

void SpeechDecoder::DecodeFrame(const unsigned char *data, short *output) {
  int fields[FIELD_COUNT] = {};
  int position = 0;
  for (const Part &part : parts) {
    int value = 0;
    for (int i = 0; i < part.bit_count; i++, position++) {
      value = value << 1 | (data[position >> 3] >> (7 - (position & 7)) & 1);
    }
    fields[part.field] |= value << part.lowest_bit;
  }

  float new_lines[ORDER];
  ReadSpectrum(fields, new_lines);
  for (int quarter = 0; quarter < 4; quarter++) {
    float excitation[QUARTER];
    for (int i = 0; i < 4; i++) {
      int index = quarter * 4 + i;
      float gain = ReadGain(index, fields[GAIN + index]);
      int shape = fields[SHAPE + index];
      if (fields[SIGN + index] != 0) {
        gain = -gain;
        shape -= 89;
      }
      for (int n = 0; n < SIXTEENTH; n++) {
        excitation[i * SIXTEENTH + n] = gain * shapes[(n - shape) & 127];
      }
    }

    // The pitch filter runs twice; the second time only sharpens, at the same loudness [2.4.8.3].
    float voiced[QUARTER];
    float sharpened[QUARTER];
    int lag = fields[LAG + quarter] + 16;
    bool is_half = fields[HALF_LAG + quarter] != 0;
    float pitch_gain = lag > 16 ? (fields[PITCH_GAIN + quarter] + 1) / 4.0f : 0;
    pitch.Run(excitation, voiced, lag, is_half, pitch_gain);
    pitch_again.Run(voiced, sharpened, lag, is_half, 0.5f * (pitch_gain < 1 ? pitch_gain : 1));
    float sharpened_energy = Energy(sharpened);
    float correction = sharpened_energy > 0 ? sqrtf(Energy(voiced) / sharpened_energy) : 0;

    float between[ORDER];
    float filter[ORDER];
    float share = (quarter + 1) / 4.0f;
    for (int i = 0; i < ORDER; i++) {
      between[i] = lines[i] * (1 - share) + new_lines[i] * share;
    }
    LinesToFilter(between, filter);

    // The voice filter, then one that hides the noise of the coding [2.4.8.4, 2.4.8.6].
    float plain[QUARTER];
    float polished[QUARTER];
    for (int n = 0; n < QUARTER; n++) {
      float sample = sharpened[n] * correction;
      for (int i = 0; i < ORDER; i++) {
        sample += filter[i] * speech[i];
      }
      float result = sample;
      float near_weight = 1;
      float far_weight = 1;
      for (int i = 0; i < ORDER; i++) {
        near_weight *= 0.625f;
        far_weight *= 0.775f;
        result += filter[i] * (far_weight * smoothed[i] - near_weight * speech[i]);
      }
      memmove(speech + 1, speech, (ORDER - 1) * sizeof(float));
      memmove(smoothed + 1, smoothed, (ORDER - 1) * sizeof(float));
      speech[0] = plain[n] = sample;
      smoothed[0] = result;
      tilt = result - 0.3f * tilt;
      polished[n] = tilt;
    }
    float polished_energy = Energy(polished);
    float wanted = polished_energy > 0 ? sqrtf(Energy(plain) / polished_energy) : 1;
    loudness = 0.9375f * loudness + 0.0625f * wanted;
    for (int n = 0; n < QUARTER; n++) {
      // The standard counts in 14 bits.
      float sample = polished[n] * loudness * 4;
      sample = sample < -32768 ? -32768 : sample > 32767 ? 32767 : sample;
      output[quarter * QUARTER + n] = (short)lrintf(sample);
    }
  }
  memcpy(lines, new_lines, sizeof(lines));
}

} // namespace

static unsigned int ReadNumber(const unsigned char *data) {
  return data[0] | data[1] << 8 | data[2] << 16 | (unsigned int)data[3] << 24;
}

bool Speech_IsSpeech(const unsigned char *data, int size) {
  return size > 12 && memcmp(data, "RIFF", 4) == 0 && memcmp(data + 8, "QLCM", 4) == 0;
}

std::vector<short> Speech_Decode(const unsigned char *data, int size) {
  const int FULL_RATE = 4;
  std::vector<short> samples;
  SpeechDecoder decoder;

  int position = 12;
  while (position + 8 <= size) {
    int length = (int)ReadNumber(data + position + 4);
    const unsigned char *chunk = data + position + 8;
    if (length < 0 || length > size - position - 8) {
      length = size - position - 8;
    }
    if (memcmp(data + position, "data", 4) == 0) {
      // The game's sounds only have full frames.
      for (int i = 0; i + 1 + FRAME_BYTES <= length && chunk[i] == FULL_RATE; i += 1 + FRAME_BYTES) {
        samples.resize(samples.size() + FRAME_SAMPLES);
        decoder.DecodeFrame(chunk + i + 1, samples.data() + samples.size() - FRAME_SAMPLES);
      }
    }
    position += 8 + length + (length & 1);
  }
  return samples;
}
