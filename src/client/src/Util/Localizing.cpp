#include "StdAfx.h"
#include "./Localizing.h"

/// for singleton
//CLocalizing _localizing;

CLocalizing::CLocalizing(void) {
  m_pTempWCBuf    = nullptr;
  m_TempWCBufSize = 0;
}

CLocalizing::~CLocalizing(void) {}

LANGID CLocalizing::GetCurrentLanguageID() {
  // Populate s_Locale with the list of keyboard layouts.
  /*UINT cKL = GetKeyboardLayoutList( 0, NULL );    
  HKL *phKL = new HKL[cKL];
  if( phKL )
  {
      GetKeyboardLayoutList( cKL, phKL );
      for( UINT i = 0; i < cKL; ++i )
      {
          return PRIMARYLANGID( LOWORD( phKL[i] ) );
  }
}*/

  HKL hKL = GetKeyboardLayout( 0 );
  return LOWORD( hKL );
}

int CLocalizing::GetCharsetFromLang(LANGID langid) {
  switch ( PRIMARYLANGID(langid) ) {
    case LANG_JAPANESE: return SHIFTJIS_CHARSET;
    case LANG_KOREAN: return HANGEUL_CHARSET;
    case LANG_CHINESE: {
      switch ( SUBLANGID(langid) ) {
        case SUBLANG_CHINESE_SIMPLIFIED:
        case SUBLANG_CHINESE_SINGAPORE: return GB2312_CHARSET; // simplified characters
        case SUBLANG_CHINESE_TRADITIONAL:
        case SUBLANG_CHINESE_HONGKONG:
        case SUBLANG_CHINESE_MACAU: return CHINESEBIG5_CHARSET; // traditional characters
      }
      return ANSI_CHARSET; // another Chinese: the default, not on into Greek below
    }
    case LANG_GREEK: return GREEK_CHARSET;
    case LANG_TURKISH: return TURKISH_CHARSET;
    case LANG_HEBREW: return HEBREW_CHARSET;
    case LANG_ARABIC: return ARABIC_CHARSET;
    case LANG_ESTONIAN:
    case LANG_LATVIAN:
    case LANG_LITHUANIAN: return BALTIC_CHARSET;
    case LANG_THAI: return THAI_CHARSET;
    case LANG_CZECH:
    case LANG_HUNGARIAN:
    case LANG_POLISH:
    case LANG_CROATIAN:
    case LANG_MACEDONIAN:
    case LANG_ROMANIAN:
    case LANG_SLOVAK:
    case LANG_SLOVENIAN: return EASTEUROPE_CHARSET;
    case LANG_RUSSIAN:
    case LANG_BELARUSIAN:
    case LANG_BULGARIAN:
    case LANG_UKRAINIAN: return RUSSIAN_CHARSET;
    default: return ANSI_CHARSET;
  }
}

int CLocalizing::GetCodePageFromCharset(int charset) {
  switch ( charset ) {
    case SHIFTJIS_CHARSET: return 932;
    case HANGUL_CHARSET: return 949;
    case GB2312_CHARSET: return 936;
    case CHINESEBIG5_CHARSET: return 950;
    case GREEK_CHARSET: return 1253;
    case TURKISH_CHARSET: return 1254;
    case HEBREW_CHARSET: return 1255;
    case ARABIC_CHARSET: return 1256;
    case BALTIC_CHARSET: return 1257;
    case THAI_CHARSET: return 874;
    case EASTEUROPE_CHARSET: return 1250;
    default: return 1252;
  }
}

int CLocalizing::GetCodePageFromLang(LANGID langid) {
  m_iCurrentCharSet = GetCharsetFromLang( langid );

  return GetCodePageFromCharset( m_iCurrentCharSet );
}

int CLocalizing::GetCurrentCodePage() {
  m_iCurrentCodePage = GetCodePageFromLang( GetCurrentLanguageID() );
  return m_iCurrentCodePage;
}

//--------------------------------------------------------------------------------
/// !! ���� inBuf �� ��ȯ���� ��Ʈ���� ���� ��ŭ ����� Ŀ���մϴ�.
//--------------------------------------------------------------------------------
int     CLocalizing::UTF8ToMBCS(LPSTR inBuf, int iInBufSize) {
  WCHAR outBuf[ 1024 ];

  int iWideCharCnt = MultiByteToWideChar( CP_UTF8, //When this is set, dwFlags must be zero.
                                          0,
                                          inBuf,
                                          iInBufSize,
                                          outBuf,
                                          0 );
  WCHAR* pOutBuf     = nullptr;
  int    iOutBufSize = 0;

  if ( iWideCharCnt >= 1024 ) {
    if ( iWideCharCnt > m_TempWCBufSize ) {
      if ( m_pTempWCBuf ) {
        delete[] m_pTempWCBuf;
        m_pTempWCBuf = nullptr;
      }

      m_pTempWCBuf    = new WCHAR[ iWideCharCnt + 10 ];
      m_TempWCBufSize = iWideCharCnt;
    }

    pOutBuf     = m_pTempWCBuf;
    iOutBufSize = m_TempWCBufSize;

  } else {
    pOutBuf     = outBuf;
    iOutBufSize = sizeof(outBuf);
  }

  /// UTF8 -> Unicode
  iWideCharCnt = MultiByteToWideChar( CP_UTF8, //When this is set, dwFlags must be zero.
                                      0,
                                      inBuf,
                                      iInBufSize,
                                      pOutBuf,
                                      iOutBufSize );

  /// Unicode -> MBCS
  return WideCharToMultiByte( CP_ACP,
                              0,
                              pOutBuf,
                              -1,
                              inBuf,
                              iInBufSize,
                              nullptr,
                              nullptr );
}

int     CLocalizing::MBCSToUTF8(LPSTR inBuf, int iInBufSize) {
  WCHAR outBuf[ 1024 ];

  /// MBCS -> Unicode
  int iWideCharCnt = MultiByteToWideChar( CP_ACP, //When this is set, dwFlags must be zero.
                                          0,
                                          inBuf,
                                          iInBufSize,
                                          outBuf,
                                          0 );

  WCHAR* pOutBuf     = nullptr;
  int    iOutBufSize = 0;

  if ( iWideCharCnt >= 1024 ) {
    if ( iWideCharCnt > m_TempWCBufSize ) {
      if ( m_pTempWCBuf ) {
        delete[] m_pTempWCBuf;
        m_pTempWCBuf = nullptr;
      }

      m_pTempWCBuf    = new WCHAR[ iWideCharCnt + 10 ];
      m_TempWCBufSize = iWideCharCnt;
    }

    pOutBuf     = m_pTempWCBuf;
    iOutBufSize = m_TempWCBufSize;

  } else {
    pOutBuf     = outBuf;
    iOutBufSize = sizeof(outBuf);
  }

  /// MBCS -> Unicode
  iWideCharCnt = MultiByteToWideChar( CP_ACP, //When this is set, dwFlags must be zero.
                                      0,
                                      inBuf,
                                      iInBufSize,
                                      pOutBuf,
                                      iOutBufSize );

  /// Unicode -> UTF8
  return WideCharToMultiByte( CP_UTF8,
                              0,
                              pOutBuf,
                              -1,
                              inBuf,
                              iInBufSize,
                              nullptr,
                              nullptr );
}

int CLocalizing::MBCSToUnicode(LPSTR inBuf, int iInBufSize, WCHAR* pOutBuf, int iOutBufSize) {
  /// UTF8 -> Unicode
  return MultiByteToWideChar( CP_ACP, //When this is set, dwFlags must be zero.
                              0,
                              inBuf,
                              iInBufSize,
                              pOutBuf,
                              iOutBufSize );
}

/// iInBufSize ������ �������� -1 �� ������ �˴ϴ�.
int CLocalizing::UnicodeToMBCS(WCHAR* pInBuf, int iInBufSize, LPSTR OutBuf, int iOutBufSize) {
  /// Unicode -> MBCS
  return WideCharToMultiByte( CP_ACP,
                              0,
                              pInBuf,
                              -1,
                              OutBuf,
                              iOutBufSize,
                              nullptr,
                              nullptr );
}
