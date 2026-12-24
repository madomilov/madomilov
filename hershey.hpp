// Hershey Simplex: the font cv2.putText draws with, so the labels in the maze look like real detections.
// Printable ASCII only. Each glyph is pairs of letters around 'R': left and right edge first, then points; a space lifts the pen.
//
// Glyphs by A. V. Hershey, taken from OpenCV (modules/imgproc/src/hershey_fonts.cpp), under this licence:
// Copyright (C) 2000-2008, Intel Corporation, all rights reserved.
// Copyright (C) 2009, Willow Garage Inc., all rights reserved.
// Redistribution and use in source and binary forms, with or without modification, are permitted provided that
// the following conditions are met:
//   * Redistributions of source code must retain the above copyright notice, this list of conditions and the
//     following disclaimer.
//   * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the
//     following disclaimer in the documentation and/or other materials provided with the distribution.
//   * The name of the copyright holders may not be used to endorse or promote products derived from this software
//     without specific prior written permission.
// This software is provided "as is" and any express or implied warranties, including the implied warranties of
// merchantability and fitness for a particular purpose, are disclaimed. In no event shall the copyright holders be
// liable for any damages arising in any way out of the use of this software.
#pragma once

inline const char* const HERSHEY[95] = {
  "JZ",  //  
  "MWRFRT RYQZR[SZRY",  // !
  "JZNFNM VFVM",  // "
  "G]OFOb UFUb JQZQ JWZW",  // #
  "H\\PBP_ TBT_ YIWGTFPFMGKIKKLMMNOOUQWRXSYUYXWZT[P[MZKX",  // $
  "F^[FYGVHSHPGNFLFJGIIIKKMMMOLPJPHNF [FI[ YTWTUUTWTYV[X[ZZ[X[VYT",  // %
  "E_\\O\\N[MZMYNXPVUTXRZP[L[JZIYHWHUISJRQNRMSKSIRGPFNGMIMKNNPQUXWZY[[[\\Z\\Y",  // &
  "NVRFRM",  // '
  "KYVBTDRGPKOPOTPYR]T`Vb",  // (
  "KYNBPDRGTKUPUTTYR]P`Nb",  // )
  "JZRLRX MOWU WOMU",  // *
  "E_RIR[ IR[R",  // +
  "MWSZR[QZRYSZS\\R^Q_",  // ,
  "E_IR[R",  // -
  "MWRYQZR[SZRY",  // .
  "G][BIb",  // /
  "H\\QFNGLJKOKRLWNZQ[S[VZXWYRYOXJVGSFQF",  // 0
  "H\\NJPISFS[",  // 1
  "H\\LKLJMHNGPFTFVGWHXJXLWNUQK[Y[",  // 2
  "H\\MFXFRNUNWOXPYSYUXXVZS[P[MZLYKW",  // 3
  "H\\UFKTZT UFU[",  // 4
  "H\\WFMFLOMNPMSMVNXPYSYUXXVZS[P[MZLYKW",  // 5
  "H\\XIWGTFRFOGMJLOLTMXOZR[S[VZXXYUYTXQVOSNRNOOMQLT",  // 6
  "H\\YFO[ KFYF",  // 7
  "H\\PFMGLILKMMONSOVPXRYTYWXYWZT[P[MZLYKWKTLRNPQOUNWMXKXIWGTFPF",  // 8
  "H\\XMWPURRSQSNRLPKMKLLINGQFRFUGWIXMXRWWUZR[P[MZLX",  // 9
  "MWRMQNROSNRM RYQZR[SZRY",  // :
  "MWRMQNROSNRM SZR[QZRYSZS\\R^Q_",  // ;
  "F^ZIJRZ[",  // <
  "E_IO[O IU[U",  // =
  "F^JIZRJ[",  // >
  "I[LKLJMHNGPFTFVGWHXJXLWNVORQRT RYQZR[SZRY",  // ?
  "DaWNVLTKQKOLNMMOMRNTOUQVTVVUWS WKWSXUYV[V\\U]S]O\\L[JYHWGTFQFNGLHJJILHOHRIUJWLYNZQ[T[WZYY",  // @
  "I[RFJ[ RFZ[ MTWT",  // A
  "G\\KFK[ KFTFWGXHYJYLXNWOTP KPTPWQXRYTYWXYWZT[K[",  // B
  "H]ZKYIWGUFQFOGMILKKNKSLVMXOZQ[U[WZYXZV",  // C
  "G\\KFK[ KFRFUGWIXKYNYSXVWXUZR[K[",  // D
  "H[LFL[ LFYF LPTP L[Y[",  // E
  "HZLFL[ LFYF LPTP",  // F
  "H]ZKYIWGUFQFOGMILKKNKSLVMXOZQ[U[WZYXZVZS USZS",  // G
  "G]KFK[ YFY[ KPYP",  // H
  "NVRFR[",  // I
  "JZVFVVUYTZR[P[NZMYLVLT",  // J
  "G\\KFK[ YFKT POY[",  // K
  "HYLFL[ L[X[",  // L
  "F^JFJ[ JFR[ ZFR[ ZFZ[",  // M
  "G]KFK[ KFY[ YFY[",  // N
  "G]PFNGLIKKJNJSKVLXNZP[T[VZXXYVZSZNYKXIVGTFPF",  // O
  "G\\KFK[ KFTFWGXHYJYMXOWPTQKQ",  // P
  "G]PFNGLIKKJNJSKVLXNZP[T[VZXXYVZSZNYKXIVGTFPF SWY]",  // Q
  "G\\KFK[ KFTFWGXHYJYLXNWOTPKP RPY[",  // R
  "H\\YIWGTFPFMGKIKKLMMNOOUQWRXSYUYXWZT[P[MZKX",  // S
  "JZRFR[ KFYF",  // T
  "G]KFKULXNZQ[S[VZXXYUYF",  // U
  "I[JFR[ ZFR[",  // V
  "F^HFM[ RFM[ RFW[ \\FW[",  // W
  "H\\KFY[ YFK[",  // X
  "I[JFRPR[ ZFRP",  // Y
  "H\\YFK[ KFYF K[Y[",  // Z
  "KYOBOb OBVB ObVb",  // [
  "G]IL[b",  // backslash
  "KYUBUb NBUB NbUb",  // ]
  "G]JTROZT JTRPZT",  // ^
  "I[J[Z[",  // _
  "LXPFUL PFOGUL",  // `
  "I\\XMX[ XPVNTMQMONMPLSLUMXOZQ[T[VZXX",  // a
  "H[LFL[ LPNNPMSMUNWPXSXUWXUZS[P[NZLX",  // b
  "I[XPVNTMQMONMPLSLUMXOZQ[T[VZXX",  // c
  "I\\XFX[ XPVNTMQMONMPLSLUMXOZQ[T[VZXX",  // d
  "I[LSXSXQWOVNTMQMONMPLSLUMXOZQ[T[VZXX",  // e
  "MYWFUFSGRJR[ OMVM",  // f
  "I\\XMX]W`VaTbQbOa XPVNTMQMONMPLSLUMXOZQ[T[VZXX",  // g
  "I\\MFM[ MQPNRMUMWNXQX[",  // h
  "NVQFRGSFREQF RMR[",  // i
  "MWRFSGTFSERF SMS^RaPbNb",  // j
  "IZMFM[ WMMW QSX[",  // k
  "NVRFR[",  // l
  "CaGMG[ GQJNLMOMQNRQR[ RQUNWMZM\\N]Q][",  // m
  "I\\MMM[ MQPNRMUMWNXQX[",  // n
  "I\\QMONMPLSLUMXOZQ[T[VZXXYUYSXPVNTMQM",  // o
  "H[LMLb LPNNPMSMUNWPXSXUWXUZS[P[NZLX",  // p
  "I\\XMXb XPVNTMQMONMPLSLUMXOZQ[T[VZXX",  // q
  "KXOMO[ OSPPRNTMWM",  // r
  "J[XPWNTMQMNNMPNRPSUTWUXWXXWZT[Q[NZMX",  // s
  "MYRFRWSZU[W[ OMVM",  // t
  "I\\MMMWNZP[S[UZXW XMX[",  // u
  "JZLMR[ XMR[",  // v
  "G]JMN[ RMN[ RMV[ ZMV[",  // w
  "J[MMX[ XMM[",  // x
  "JZLMR[ XMR[P_NaLbKb",  // y
  "J[XMM[ MMXM M[X[",  // z
  "KYTBQEPHPJQMSOSPORSTSUQWPZP\\Q_Tb",  // {
  "NVRBRb",  // |
  "KYPBSETHTJSMQOQPURQTQUSWTZT\\S_Pb",  // }
  "F^IUISJPLONOPPTSVTXTZS[Q ISJQLPNPPQTTVUXUZT[Q[O",  // ~
};
