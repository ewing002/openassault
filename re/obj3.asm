e0000: pushal   
e0001: sub      ecx, ecx
e0003: sub      edi, edi
e0005: sub      eax, eax
e0007: test     ecx, 1
e000d: je       0xe0013
e000f: or       ax, 0x1f
e0013: test     ecx, 0x40
e0019: je       0xe001f
e001b: or       ax, 0x7e0
e001f: test     ecx, 0x800
e0025: je       0xe002b
e0027: or       ax, 0xf800
e002b: mov      word ptr [edi + 0x253d00], ax
e0032: mov      eax, 0xffffffff
e0037: test     ecx, 1
e003d: jne      0xe0042
e003f: and      eax, 0xffffffe0
e0042: test     ecx, 0x40
e0048: jne      0xe004f
e004a: and      eax, 0xfffff81f
e004f: test     ecx, 0x800
e0055: jne      0xe005c
e0057: and      eax, 0xffff07ff
e005c: mov      word ptr [edi + 0x255d00], ax
e0063: add      edi, 2
e0066: inc      ecx
e0067: cmp      ecx, 0x1000
e006d: jne      0xe0005
e006f: popal    
e0070: ret      
e0071: xor      ecx, ecx
e0073: or       cx, ax
e0076: je       0xe0091
e0078: mov      ax, word ptr [edi]
e007b: mov      ebx, eax
e007d: xor      ebx, ecx
e007f: add      eax, ecx
e0081: xor      ebx, eax
e0083: shr      ebx, 5
e0086: or       ax, word ptr [ebx + ebx + 0x253d00]
e008e: mov      word ptr [edi], ax
e0091: ret      
e0092: mov      ecx, 0xffff
e0097: xor      cx, ax
e009a: cmp      ecx, 0xffff
e00a0: je       0xe00bb
e00a2: mov      ax, word ptr [edi]
e00a5: mov      ebx, eax
e00a7: xor      ebx, ecx
e00a9: add      eax, ecx
e00ab: xor      ebx, eax
e00ad: shr      ebx, 5
e00b0: and      ax, word ptr [ebx + ebx + 0x255d00]
e00b8: mov      word ptr [edi], ax
e00bb: ret      
e00bc: or       eax, eax
e00be: je       0xe00d7
e00c0: shr      eax, 1
e00c2: and      eax, 0x7bef7bef
e00c7: mov      bx, word ptr [edi]
e00ca: shr      ebx, 1
e00cc: and      ebx, 0x7bef7bef
e00d2: add      ebx, eax
e00d4: mov      word ptr [edi], bx
e00d7: ret      
e00d8: enter    0, 0
e00dc: mov      eax, dword ptr [ebp + 8]
e00df: imul     ebx
e00e1: mov      ebx, eax
e00e3: mov      edi, edx
e00e5: mov      eax, dword ptr [ebp + 0xc]
e00e8: imul     ecx
e00ea: add      ebx, eax
e00ec: adc      edi, edx
e00ee: mov      eax, dword ptr [ebp + 0x10]
e00f1: imul     esi
e00f3: add      eax, ebx
e00f5: adc      edx, edi
e00f7: shrd     eax, edx, 0xe
e00fb: leave    
e00fc: ret      
e00fd: enter    0, 0
e0101: push     ebp
e0102: push     es
e0103: mov      dword ptr [0x183558], eax
e0108: mov      dword ptr [0x183554], ebx
e010e: mov      ebx, dword ptr [ebp + 8]
e0111: shr      ebx, 0x10
e0114: mov      bx, word ptr [ebp + 8]
e0118: mov      ebp, ecx
e011a: mov      cx, ds
e011d: mov      es, ecx
e011f: add      edx, edx
e0121: add      ebp, ebp
e0123: mov      dword ptr [0x183540], edx
e0129: jmp      0xe05d5
e012e: mov      ecx, dword ptr [0x183554]
e0134: jmp      0xe034c
e0139: mov      eax, dword ptr [esi]
e013b: cmp      ax, bx
e013e: je       0xe0157
e0140: mov      dx, word ptr [edi]
e0143: shr      edx, 1
e0145: and      edx, 0x7bef7bef
e014b: shr      eax, 1
e014d: and      eax, 0x7bef7bef
e0152: add      eax, edx
e0154: mov      word ptr [edi], ax
e0157: mov      eax, dword ptr [esi + 2]
e015a: cmp      ax, bx
e015d: je       0xe0178
e015f: mov      dx, word ptr [edi + 2]
e0163: shr      edx, 1
e0165: and      edx, 0x7bef7bef
e016b: shr      eax, 1
e016d: and      eax, 0x7bef7bef
e0172: add      eax, edx
e0174: mov      word ptr [edi + 2], ax
e0178: mov      eax, dword ptr [esi + 4]
e017b: cmp      ax, bx
e017e: je       0xe0199
e0180: mov      dx, word ptr [edi + 4]
e0184: shr      edx, 1
e0186: and      edx, 0x7bef7bef
e018c: shr      eax, 1
e018e: and      eax, 0x7bef7bef
e0193: add      eax, edx
e0195: mov      word ptr [edi + 4], ax
e0199: mov      eax, dword ptr [esi + 6]
e019c: cmp      ax, bx
e019f: je       0xe01ba
e01a1: mov      dx, word ptr [edi + 6]
e01a5: shr      edx, 1
e01a7: and      edx, 0x7bef7bef
e01ad: shr      eax, 1
e01af: and      eax, 0x7bef7bef
e01b4: add      eax, edx
e01b6: mov      word ptr [edi + 6], ax
e01ba: mov      eax, dword ptr [esi + 8]
e01bd: cmp      ax, bx
e01c0: je       0xe01db
e01c2: mov      dx, word ptr [edi + 8]
e01c6: shr      edx, 1
e01c8: and      edx, 0x7bef7bef
e01ce: shr      eax, 1
e01d0: and      eax, 0x7bef7bef
e01d5: add      eax, edx
e01d7: mov      word ptr [edi + 8], ax
e01db: mov      eax, dword ptr [esi + 0xa]
e01de: cmp      ax, bx
e01e1: je       0xe01fc
e01e3: mov      dx, word ptr [edi + 0xa]
e01e7: shr      edx, 1
e01e9: and      edx, 0x7bef7bef
e01ef: shr      eax, 1
e01f1: and      eax, 0x7bef7bef
e01f6: add      eax, edx
e01f8: mov      word ptr [edi + 0xa], ax
e01fc: mov      eax, dword ptr [esi + 0xc]
e01ff: cmp      ax, bx
e0202: je       0xe021d
e0204: mov      dx, word ptr [edi + 0xc]
e0208: shr      edx, 1
e020a: and      edx, 0x7bef7bef
e0210: shr      eax, 1
e0212: and      eax, 0x7bef7bef
e0217: add      eax, edx
e0219: mov      word ptr [edi + 0xc], ax
e021d: mov      eax, dword ptr [esi + 0xe]
e0220: cmp      ax, bx
e0223: je       0xe023e
e0225: mov      dx, word ptr [edi + 0xe]
e0229: shr      edx, 1
e022b: and      edx, 0x7bef7bef
e0231: shr      eax, 1
e0233: and      eax, 0x7bef7bef
e0238: add      eax, edx
e023a: mov      word ptr [edi + 0xe], ax
e023e: mov      eax, dword ptr [esi + 0x10]
e0241: cmp      ax, bx
e0244: je       0xe025f
e0246: mov      dx, word ptr [edi + 0x10]
e024a: shr      edx, 1
e024c: and      edx, 0x7bef7bef
e0252: shr      eax, 1
e0254: and      eax, 0x7bef7bef
e0259: add      eax, edx
e025b: mov      word ptr [edi + 0x10], ax
e025f: mov      eax, dword ptr [esi + 0x12]
e0262: cmp      ax, bx
e0265: je       0xe0280
e0267: mov      dx, word ptr [edi + 0x12]
e026b: shr      edx, 1
e026d: and      edx, 0x7bef7bef
e0273: shr      eax, 1
e0275: and      eax, 0x7bef7bef
e027a: add      eax, edx
e027c: mov      word ptr [edi + 0x12], ax
e0280: mov      eax, dword ptr [esi + 0x14]
e0283: cmp      ax, bx
e0286: je       0xe02a1
e0288: mov      dx, word ptr [edi + 0x14]
e028c: shr      edx, 1
e028e: and      edx, 0x7bef7bef
e0294: shr      eax, 1
e0296: and      eax, 0x7bef7bef
e029b: add      eax, edx
e029d: mov      word ptr [edi + 0x14], ax
e02a1: mov      eax, dword ptr [esi + 0x16]
e02a4: cmp      ax, bx
e02a7: je       0xe02c2
e02a9: mov      dx, word ptr [edi + 0x16]
e02ad: shr      edx, 1
e02af: and      edx, 0x7bef7bef
e02b5: shr      eax, 1
e02b7: and      eax, 0x7bef7bef
e02bc: add      eax, edx
e02be: mov      word ptr [edi + 0x16], ax
e02c2: mov      eax, dword ptr [esi + 0x18]
e02c5: cmp      ax, bx
e02c8: je       0xe02e3
e02ca: mov      dx, word ptr [edi + 0x18]
e02ce: shr      edx, 1
e02d0: and      edx, 0x7bef7bef
e02d6: shr      eax, 1
e02d8: and      eax, 0x7bef7bef
e02dd: add      eax, edx
e02df: mov      word ptr [edi + 0x18], ax
e02e3: mov      eax, dword ptr [esi + 0x1a]
e02e6: cmp      ax, bx
e02e9: je       0xe0304
e02eb: mov      dx, word ptr [edi + 0x1a]
e02ef: shr      edx, 1
e02f1: and      edx, 0x7bef7bef
e02f7: shr      eax, 1
e02f9: and      eax, 0x7bef7bef
e02fe: add      eax, edx
e0300: mov      word ptr [edi + 0x1a], ax
e0304: mov      eax, dword ptr [esi + 0x1c]
e0307: cmp      ax, bx
e030a: je       0xe0325
e030c: mov      dx, word ptr [edi + 0x1c]
e0310: shr      edx, 1
e0312: and      edx, 0x7bef7bef
e0318: shr      eax, 1
e031a: and      eax, 0x7bef7bef
e031f: add      eax, edx
e0321: mov      word ptr [edi + 0x1c], ax
e0325: mov      eax, dword ptr [esi + 0x1e]
e0328: cmp      ax, bx
e032b: je       0xe0346
e032d: mov      dx, word ptr [edi + 0x1e]
e0331: shr      edx, 1
e0333: and      edx, 0x7bef7bef
e0339: shr      eax, 1
e033b: and      eax, 0x7bef7bef
e0340: add      eax, edx
e0342: mov      word ptr [edi + 0x1e], ax
e0346: add      esi, 0x20
e0349: add      edi, 0x20
e034c: sub      ecx, 0x10
e034f: jge      0xe0139
e0355: add      ecx, 0x10
e0358: sub      ecx, 2
e035b: jl       0xe05a4
e0361: lodsw    ax, word ptr [esi]
e0363: cmp      ax, bx
e0366: je       0xe037f
e0368: mov      dx, word ptr [edi]
e036b: shr      edx, 1
e036d: and      edx, 0x7bef7bef
e0373: shr      eax, 1
e0375: and      eax, 0x7bef7bef
e037a: add      eax, edx
e037c: mov      word ptr [edi], ax
e037f: lodsw    ax, word ptr [esi]
e0381: cmp      ax, bx
e0384: je       0xe039f
e0386: mov      dx, word ptr [edi + 2]
e038a: shr      edx, 1
e038c: and      edx, 0x7bef7bef
e0392: shr      eax, 1
e0394: and      eax, 0x7bef7bef
e0399: add      eax, edx
e039b: mov      word ptr [edi + 2], ax
e039f: add      edi, 4
e03a2: sub      ecx, 2
e03a5: jl       0xe05a4
e03ab: lodsw    ax, word ptr [esi]
e03ad: cmp      ax, bx
e03b0: je       0xe03c9
e03b2: mov      dx, word ptr [edi]
e03b5: shr      edx, 1
e03b7: and      edx, 0x7bef7bef
e03bd: shr      eax, 1
e03bf: and      eax, 0x7bef7bef
e03c4: add      eax, edx
e03c6: mov      word ptr [edi], ax
e03c9: lodsw    ax, word ptr [esi]
e03cb: cmp      ax, bx
e03ce: je       0xe03e9
e03d0: mov      dx, word ptr [edi + 2]
e03d4: shr      edx, 1
e03d6: and      edx, 0x7bef7bef
e03dc: shr      eax, 1
e03de: and      eax, 0x7bef7bef
e03e3: add      eax, edx
e03e5: mov      word ptr [edi + 2], ax
e03e9: add      edi, 4
e03ec: sub      ecx, 2
e03ef: jl       0xe05a4
e03f5: lodsw    ax, word ptr [esi]
e03f7: cmp      ax, bx
e03fa: je       0xe0413
e03fc: mov      dx, word ptr [edi]
e03ff: shr      edx, 1
e0401: and      edx, 0x7bef7bef
e0407: shr      eax, 1
e0409: and      eax, 0x7bef7bef
e040e: add      eax, edx
e0410: mov      word ptr [edi], ax
e0413: lodsw    ax, word ptr [esi]
e0415: cmp      ax, bx
e0418: je       0xe0433
e041a: mov      dx, word ptr [edi + 2]
e041e: shr      edx, 1
e0420: and      edx, 0x7bef7bef
e0426: shr      eax, 1
e0428: and      eax, 0x7bef7bef
e042d: add      eax, edx
e042f: mov      word ptr [edi + 2], ax
e0433: add      edi, 4
e0436: sub      ecx, 2
e0439: jl       0xe05a4
e043f: lodsw    ax, word ptr [esi]
e0441: cmp      ax, bx
e0444: je       0xe045d
e0446: mov      dx, word ptr [edi]
e0449: shr      edx, 1
e044b: and      edx, 0x7bef7bef
e0451: shr      eax, 1
e0453: and      eax, 0x7bef7bef
e0458: add      eax, edx
e045a: mov      word ptr [edi], ax
e045d: lodsw    ax, word ptr [esi]
e045f: cmp      ax, bx
e0462: je       0xe047d
e0464: mov      dx, word ptr [edi + 2]
e0468: shr      edx, 1
e046a: and      edx, 0x7bef7bef
e0470: shr      eax, 1
e0472: and      eax, 0x7bef7bef
e0477: add      eax, edx
e0479: mov      word ptr [edi + 2], ax
e047d: add      edi, 4
e0480: sub      ecx, 2
e0483: jl       0xe05a4
e0489: lodsw    ax, word ptr [esi]
e048b: cmp      ax, bx
e048e: je       0xe04a7
e0490: mov      dx, word ptr [edi]
e0493: shr      edx, 1
e0495: and      edx, 0x7bef7bef
e049b: shr      eax, 1
e049d: and      eax, 0x7bef7bef
e04a2: add      eax, edx
e04a4: mov      word ptr [edi], ax
e04a7: lodsw    ax, word ptr [esi]
e04a9: cmp      ax, bx
e04ac: je       0xe04c7
e04ae: mov      dx, word ptr [edi + 2]
e04b2: shr      edx, 1
e04b4: and      edx, 0x7bef7bef
e04ba: shr      eax, 1
e04bc: and      eax, 0x7bef7bef
e04c1: add      eax, edx
e04c3: mov      word ptr [edi + 2], ax
e04c7: add      edi, 4
e04ca: sub      ecx, 2
e04cd: jl       0xe05a4
e04d3: lodsw    ax, word ptr [esi]
e04d5: cmp      ax, bx
e04d8: je       0xe04f1
e04da: mov      dx, word ptr [edi]
e04dd: shr      edx, 1
e04df: and      edx, 0x7bef7bef
e04e5: shr      eax, 1
e04e7: and      eax, 0x7bef7bef
e04ec: add      eax, edx
e04ee: mov      word ptr [edi], ax
e04f1: lodsw    ax, word ptr [esi]
e04f3: cmp      ax, bx
e04f6: je       0xe0511
e04f8: mov      dx, word ptr [edi + 2]
e04fc: shr      edx, 1
e04fe: and      edx, 0x7bef7bef
e0504: shr      eax, 1
e0506: and      eax, 0x7bef7bef
e050b: add      eax, edx
e050d: mov      word ptr [edi + 2], ax
e0511: add      edi, 4
e0514: sub      ecx, 2
e0517: jl       0xe05a4
e051d: lodsw    ax, word ptr [esi]
e051f: cmp      ax, bx
e0522: je       0xe053b
e0524: mov      dx, word ptr [edi]
e0527: shr      edx, 1
e0529: and      edx, 0x7bef7bef
e052f: shr      eax, 1
e0531: and      eax, 0x7bef7bef
e0536: add      eax, edx
e0538: mov      word ptr [edi], ax
e053b: lodsw    ax, word ptr [esi]
e053d: cmp      ax, bx
e0540: je       0xe055b
e0542: mov      dx, word ptr [edi + 2]
e0546: shr      edx, 1
e0548: and      edx, 0x7bef7bef
e054e: shr      eax, 1
e0550: and      eax, 0x7bef7bef
e0555: add      eax, edx
e0557: mov      word ptr [edi + 2], ax
e055b: add      edi, 4
e055e: sub      ecx, 2
e0561: jl       0xe05a4
e0563: lodsw    ax, word ptr [esi]
e0565: cmp      ax, bx
e0568: je       0xe0581
e056a: mov      dx, word ptr [edi]
e056d: shr      edx, 1
e056f: and      edx, 0x7bef7bef
e0575: shr      eax, 1
e0577: and      eax, 0x7bef7bef
e057c: add      eax, edx
e057e: mov      word ptr [edi], ax
e0581: lodsw    ax, word ptr [esi]
e0583: cmp      ax, bx
e0586: je       0xe05a1
e0588: mov      dx, word ptr [edi + 2]
e058c: shr      edx, 1
e058e: and      edx, 0x7bef7bef
e0594: shr      eax, 1
e0596: and      eax, 0x7bef7bef
e059b: add      eax, edx
e059d: mov      word ptr [edi + 2], ax
e05a1: add      edi, 4
e05a4: test     ecx, 1
e05aa: je       0xe05cd
e05ac: lodsw    ax, word ptr [esi]
e05ae: cmp      ax, bx
e05b1: je       0xe05ca
e05b3: mov      dx, word ptr [edi]
e05b6: shr      edx, 1
e05b8: and      edx, 0x7bef7bef
e05be: shr      eax, 1
e05c0: and      eax, 0x7bef7bef
e05c5: add      eax, edx
e05c7: mov      word ptr [edi], ax
e05ca: add      edi, 2
e05cd: add      esi, dword ptr [0x183540]
e05d3: add      edi, ebp
e05d5: dec      dword ptr [0x183558]
e05db: jns      0xe012e
e05e1: pop      es
e05e2: pop      ebp
e05e3: leave    
e05e4: ret      
e05e5: enter    0, 0
e05e9: push     ebp
e05ea: push     es
e05eb: mov      dword ptr [0x183558], eax
e05f0: mov      dword ptr [0x183554], ebx
e05f6: mov      bx, word ptr [ebp + 0xc]
e05fa: mov      word ptr [0x1834e4], bx
e0601: mov      bx, word ptr [ebp + 8]
e0605: mov      ebp, ecx
e0607: mov      cx, ds
e060a: mov      es, ecx
e060c: add      edx, edx
e060e: add      ebp, ebp
e0610: jmp      0xe0637
e0612: mov      ecx, dword ptr [0x183554]
e0618: mov      ax, word ptr [esi]
e061b: cmp      ax, bx
e061e: je       0xe062a
e0620: and      ax, word ptr [0x1834e4]
e0627: mov      word ptr [edi], ax
e062a: add      esi, 2
e062d: add      edi, 2
e0630: dec      ecx
e0631: jg       0xe0618
e0633: add      esi, edx
e0635: add      edi, ebp
e0637: dec      dword ptr [0x183558]
e063d: jns      0xe0612
e063f: pop      es
e0640: pop      ebp
e0641: leave    
e0642: ret      
e0643: enter    0, 0
e0647: push     ebp
e0648: push     es
e0649: mov      dword ptr [0x183558], eax
e064e: mov      dword ptr [0x183554], ebx
e0654: mov      bx, word ptr [ebp + 8]
e0658: mov      word ptr [0x1834e6], bx
e065f: mov      ebp, ecx
e0661: mov      cx, ds
e0664: mov      es, ecx
e0666: add      edx, edx
e0668: add      ebp, ebp
e066a: mov      dword ptr [0x183540], edx
e0670: jmp      0xe06b2
e0672: mov      ecx, dword ptr [0x183554]
e0678: xor      edx, edx
e067a: mov      dx, word ptr [esi]
e067d: cmp      dx, word ptr [0x1834e6]
e0684: je       0xe06a1
e0686: xor      eax, eax
e0688: mov      ax, word ptr [edi]
e068b: mov      ebx, eax
e068d: xor      ebx, edx
e068f: add      eax, edx
e0691: xor      ebx, eax
e0693: shr      ebx, 5
e0696: or       ax, word ptr [ebx + ebx + 0x253d00]
e069e: mov      word ptr [edi], ax
e06a1: add      esi, 2
e06a4: add      edi, 2
e06a7: dec      ecx
e06a8: jg       0xe0678
e06aa: add      esi, dword ptr [0x183540]
e06b0: add      edi, ebp
e06b2: dec      dword ptr [0x183558]
e06b8: jns      0xe0672
e06ba: pop      es
e06bb: pop      ebp
e06bc: leave    
e06bd: ret      
e06be: enter    0, 0
e06c2: leave    
e06c3: ret      
e06c4: enter    0, 0
e06c8: push     es
e06c9: push     ds
e06ca: pop      es
e06cb: mov      eax, dword ptr [ebp + 0x20]
e06ce: mov      dword ptr [0x1834f0], eax
e06d3: mov      eax, dword ptr [ebp + 0x24]
e06d6: mov      dword ptr [0x1834f4], eax
e06db: mov      eax, dword ptr [ebp + 0x1c]
e06de: add      dword ptr [ebp + 0x1c], eax
e06e1: mov      eax, dword ptr [ebp + 0x10]
e06e4: add      dword ptr [ebp + 0x10], eax
e06e7: mov      eax, dword ptr [ebp + 0x14]
e06ea: shl      eax, 0x10
e06ed: mov      dword ptr [0x1834fc], eax
e06f2: mov      dword ptr [0x183504], eax
e06f7: mov      eax, dword ptr [ebp + 0x18]
e06fa: shl      eax, 0x10
e06fd: mov      dword ptr [0x183500], eax
e0702: mov      dword ptr [0x183508], eax
e0707: mov      eax, dword ptr [0x183504]
e070c: mov      dword ptr [0x18350c], eax
e0711: mov      dword ptr [0x183510], 0
e071b: mov      eax, dword ptr [ebp + 0x28]
e071e: sub      eax, dword ptr [0x183528]
e0724: jns      0xe075d
e0726: neg      eax
e0728: sub      dword ptr [0x1834f0], eax
e072e: test     dword ptr [0x1834f0], 0xffffffff
e0738: jle      0xe08cd
e073e: imul     dword ptr [0x183504]
e0744: idiv     dword ptr [ebp + 0x20]
e0747: sub      dword ptr [0x1834fc], eax
e074d: rol      eax, 0x10
e0750: mov      dword ptr [0x18350c], eax
e0755: mov      eax, dword ptr [0x183528]
e075a: mov      dword ptr [ebp + 0x28], eax
e075d: mov      eax, dword ptr [ebp + 0x28]
e0760: add      eax, dword ptr [0x1834f0]
e0766: dec      eax
e0767: sub      eax, dword ptr [0x183530]
e076d: jle      0xe0794
e076f: sub      dword ptr [0x1834f0], eax
e0775: test     dword ptr [0x1834f0], 0xffffffff
e077f: jle      0xe08cd
e0785: imul     dword ptr [0x183504]
e078b: idiv     dword ptr [ebp + 0x20]
e078e: sub      dword ptr [0x1834fc], eax
e0794: mov      eax, dword ptr [ebp + 0x2c]
e0797: sub      eax, dword ptr [0x18352c]
e079d: jns      0xe07d6
e079f: neg      eax
e07a1: sub      dword ptr [0x1834f4], eax
e07a7: test     dword ptr [0x1834f4], 0xffffffff
e07b1: jle      0xe08cd
e07b7: imul     dword ptr [0x183508]
e07bd: idiv     dword ptr [ebp + 0x24]
e07c0: sub      dword ptr [0x183500], eax
e07c6: rol      eax, 0x10
e07c9: mov      dword ptr [0x183510], eax
e07ce: mov      eax, dword ptr [0x18352c]
e07d3: mov      dword ptr [ebp + 0x2c], eax
e07d6: mov      eax, dword ptr [ebp + 0x2c]
e07d9: add      eax, dword ptr [0x1834f4]
e07df: dec      eax
e07e0: sub      eax, dword ptr [0x183534]
e07e6: jle      0xe080d
e07e8: sub      dword ptr [0x1834f4], eax
e07ee: test     dword ptr [0x1834f4], 0xffffffff
e07f8: jle      0xe08cd
e07fe: imul     dword ptr [0x183508]
e0804: idiv     dword ptr [ebp + 0x24]
e0807: sub      dword ptr [0x183500], eax
e080d: mov      eax, dword ptr [ebp + 8]
e0810: mov      dword ptr [0x1834f8], eax
e0815: mov      edi, dword ptr [ebp + 0xc]
e0818: mov      eax, dword ptr [ebp + 0x2c]
e081b: imul     eax, dword ptr [ebp + 0x1c]
e081f: add      eax, dword ptr [ebp + 0x28]
e0822: add      eax, dword ptr [ebp + 0x28]
e0825: add      edi, eax
e0827: mov      eax, dword ptr [0x1834fc]
e082c: mov      ebx, dword ptr [0x1834f0]
e0832: cdq      
e0833: idiv     ebx
e0835: rol      eax, 0x10
e0838: mov      dword ptr [0x183514], eax
e083d: mov      eax, dword ptr [0x183500]
e0842: mov      ebx, dword ptr [0x1834f4]
e0848: cdq      
e0849: idiv     ebx
e084b: rol      eax, 0x10
e084e: mov      dword ptr [0x183518], eax
e0853: mov      eax, dword ptr [ebp + 0x10]
e0856: mov      dword ptr [0x183520], eax
e085b: mov      eax, dword ptr [ebp + 0x1c]
e085e: sub      eax, dword ptr [0x1834f0]
e0864: sub      eax, dword ptr [0x1834f0]
e086a: mov      dword ptr [0x183524], eax
e086f: push     ebp
e0870: mov      ebx, dword ptr [0x183514]
e0876: mov      ebp, dword ptr [0x183510]
e087c: mov      eax, dword ptr [0x1834f4]
e0881: mov      dword ptr [0x183538], eax
e0886: mov      esi, dword ptr [0x1834f8]
e088c: movzx    edx, bp
e088f: imul     edx, dword ptr [0x183520]
e0896: add      esi, edx
e0898: mov      edx, dword ptr [0x18350c]
e089e: mov      ecx, dword ptr [0x1834f0]
e08a4: add      edx, ebx
e08a6: adc      edx, 0
e08a9: movsx    eax, dx
e08ac: mov      ax, word ptr [esi + eax*2]
e08b0: stosw    word ptr es:[edi], ax
e08b2: dec      ecx
e08b3: jg       0xe08a4
e08b5: add      ebp, dword ptr [0x183518]
e08bb: adc      ebp, 0
e08be: add      edi, dword ptr [0x183524]
e08c4: dec      dword ptr [0x183538]
e08ca: jg       0xe0886
e08cc: pop      ebp
e08cd: pop      es
e08ce: leave    
e08cf: ret      
e08d0: movsx    ecx, word ptr [esi]
e08d3: add      esi, 2
e08d6: or       ecx, ecx
e08d8: jl       0xe08e6
e08da: je       0xe08ec
e08dc: sar      ecx, 1
e08de: rep movsd dword ptr es:[edi], dword ptr [esi]
e08e0: jae      0xe08d0
e08e2: movsw    word ptr es:[edi], word ptr [esi]
e08e4: jmp      0xe08d0
e08e6: sub      edi, ecx
e08e8: sub      edi, ecx
e08ea: jmp      0xe08d0
e08ec: ret      
e08ed: movsx    ecx, word ptr [esi]
e08f0: add      esi, 2
e08f3: or       ecx, ecx
e08f5: jl       0xe0928
e08f7: je       0xe092e
e08f9: mov      edx, ecx
e08fb: sar      ecx, 1
e08fd: jmp      0xe090c
e08ff: mov      eax, dword ptr [esi]
e0901: shr      eax, 1
e0903: and      eax, 0x7bef7bef
e0908: stosd    dword ptr es:[edi], eax
e0909: add      esi, 4
e090c: dec      ecx
e090d: jge      0xe08ff
e090f: test     edx, 1
e0915: je       0xe08ed
e0917: mov      ax, word ptr [esi]
e091a: shr      eax, 1
e091c: and      eax, 0x7bef7bef
e0921: stosw    word ptr es:[edi], ax
e0923: add      esi, 2
e0926: jmp      0xe08ed
e0928: sub      edi, ecx
e092a: sub      edi, ecx
e092c: jmp      0xe08ed
e092e: ret      
e092f: movsx    ecx, word ptr [esi]
e0932: add      esi, 2
e0935: or       ecx, ecx
e0937: jl       0xe0965
e0939: je       0xe096b
e093b: mov      edx, 0xffff
e0940: xor      dx, word ptr [esi]
e0943: xor      eax, eax
e0945: mov      ax, word ptr [edi]
e0948: mov      ebx, eax
e094a: xor      ebx, edx
e094c: add      eax, edx
e094e: xor      ebx, eax
e0950: shr      ebx, 5
e0953: and      ax, word ptr [ebx + ebx + 0x255d00]
e095b: stosw    word ptr es:[edi], ax
e095d: add      esi, 2
e0960: dec      ecx
e0961: jne      0xe093b
e0963: jmp      0xe092f
e0965: sub      edi, ecx
e0967: sub      edi, ecx
e0969: jmp      0xe092f
e096b: ret      
e096c: xor      eax, eax
e096e: xor      edx, edx
e0970: movsx    ecx, word ptr [esi]
e0973: add      esi, 2
e0976: or       ecx, ecx
e0978: jl       0xe099d
e097a: je       0xe09a3
e097c: mov      ax, word ptr [edi]
e097f: shr      eax, 1
e0981: and      eax, 0x7bef7bef
e0986: mov      dx, word ptr [esi]
e0989: shr      edx, 1
e098b: and      edx, 0x7bef7bef
e0991: add      eax, edx
e0993: stosw    word ptr es:[edi], ax
e0995: add      esi, 2
e0998: dec      ecx
e0999: jne      0xe097c
e099b: jmp      0xe0970
e099d: sub      edi, ecx
e099f: sub      edi, ecx
e09a1: jmp      0xe0970
e09a3: ret      
e09a4: pushal   
e09a5: mov      edx, eax
e09a7: mov      ebx, eax
e09a9: mov      ecx, eax
e09ab: dec      edx
e09ac: mov      dword ptr [0x257d00], edx
e09b2: mov      eax, ebx
e09b4: dec      ebx
e09b5: sub      edx, edx
e09b7: or       ebx, ebx
e09b9: jge      0xe0a13
e09bb: dec      eax
e09bc: mov      esi, ecx
e09be: sub      esi, edx
e09c0: mov      dword ptr [0x257d08], esi
e09c6: mov      esi, dword ptr [0x257d00]
e09cc: add      esi, eax
e09ce: mov      edi, dword ptr [0x257d08]
e09d4: mov      dword ptr [esi*4 + 0x258064], edi
e09db: lea      edi, [ecx + edx]
e09de: mov      dword ptr [esi*4 + 0x258518], edi
e09e5: mov      esi, dword ptr [0x257d00]
e09eb: mov      dword ptr [0x257d04], edi
e09f1: sub      esi, eax
e09f3: mov      edi, dword ptr [0x257d08]
e09f9: add      ebx, eax
e09fb: mov      dword ptr [esi*4 + 0x258064], edi
e0a02: mov      edi, dword ptr [0x257d04]
e0a08: add      ebx, eax
e0a0a: mov      dword ptr [esi*4 + 0x258518], edi
e0a11: jmp      0xe0a19
e0a13: sub      ebx, edx
e0a15: sub      ebx, edx
e0a17: dec      ebx
e0a18: inc      edx
e0a19: or       eax, eax
e0a1b: jne      0xe09b7
e0a1d: popal    
e0a1e: ret      
e0a1f: push     ebp
e0a20: fnstcw   word ptr [0x257d0c]
e0a26: mov      bp, word ptr [0x257d0c]
e0a2d: or       ebp, 0xc00
e0a33: mov      word ptr [0x257d0e], bp
e0a3a: fldcw    word ptr [0x257d0e]
e0a40: lea      ebp, [ebx*2 - 1]
e0a47: mov      dword ptr [0x258050], ebp
e0a4d: mov      dword ptr [0x258054], ebp
e0a53: mov      dword ptr [0x258044], edi
e0a59: mov      dword ptr [0x258048], ecx
e0a5f: shr      edx, 1
e0a61: and      edx, 0x7bef7bef
e0a67: mov      dword ptr [0x25804c], edx
e0a6d: fild     dword ptr [0x258054]
e0a73: fstp     dword ptr [0x258058]
e0a79: cmp      dword ptr [0x1834b8], ebx
e0a7f: je       0xe0a9b
e0a81: cmp      ebx, 0x96
e0a87: jg       0xe0d10
e0a8d: push     eax
e0a8e: mov      eax, ebx
e0a90: mov      dword ptr [0x1834b8], eax
e0a95: call     0xe09a4
e0a9a: pop      eax
e0a9b: mov      edi, 0x257d1c
e0aa0: mov      dword ptr [0x257d10], esi
e0aa6: mov      ecx, eax
e0aa8: dec      ecx
e0aa9: sub      ebp, ebp
e0aab: lea      edx, [esi + 8]
e0aae: mov      ebx, esi
e0ab0: fld      dword ptr [edx + 4]
e0ab3: fcomp    dword ptr [ebx + 4]
e0ab6: wait     
e0ab7: fnstsw   ax
e0ab9: sahf     
e0aba: ja       0xe0abe
e0abc: xchg     edx, ebx
e0abe: cmp      dword ptr [edx + 4], 0
e0ac2: jl       0xe0b8a
e0ac8: fld      dword ptr [ebx + 4]
e0acb: fcomp    dword ptr [0x258058]
e0ad1: wait     
e0ad2: fnstsw   ax
e0ad4: sahf     
e0ad5: ja       0xe0b8a
e0adb: fld      dword ptr [edx]
e0add: fsub     dword ptr [ebx]
e0adf: fld      dword ptr [edx + 4]
e0ae2: fsub     dword ptr [ebx + 4]
e0ae5: fdivp    st(1)
e0ae7: fstp     dword ptr [edi + 4]
e0aea: cmp      dword ptr [ebx + 4], 0
e0aee: jg       0xe0b35
e0af0: fld      dword ptr [0x1834b0]
e0af6: fsub     dword ptr [ebx + 4]
e0af9: fmul     dword ptr [edi + 4]
e0afc: fadd     dword ptr [ebx]
e0afe: fstp     dword ptr [edi]
e0b00: fld      dword ptr [0x1834b0]
e0b06: fistp    dword ptr [edi + 8]
e0b09: fld      dword ptr [edx + 4]
e0b0c: fsub     dword ptr [0x1834b0]
e0b12: fistp    dword ptr [edi + 0xc]
e0b15: mov      eax, dword ptr [edi + 0xc]
e0b18: cmp      eax, dword ptr [edi + 8]
e0b1b: jle      0xe0b8a
e0b1d: fld      dword ptr [edi]
e0b1f: fmul     dword ptr [0x1834b4]
e0b25: fld      dword ptr [edi + 4]
e0b28: fmul     dword ptr [0x1834b4]
e0b2e: fistp    dword ptr [edi + 4]
e0b31: fistp    dword ptr [edi]
e0b33: jmp      0xe0b86
e0b35: fld      dword ptr [ebx + 4]
e0b38: fadd     dword ptr [0x1834b0]
e0b3e: frndint  
e0b40: fadd     dword ptr [0x1834b0]
e0b46: fsub     dword ptr [ebx + 4]
e0b49: fmul     dword ptr [edi + 4]
e0b4c: fadd     dword ptr [ebx]
e0b4e: fstp     dword ptr [edi]
e0b50: fld      dword ptr [ebx + 4]
e0b53: fadd     dword ptr [0x1834b0]
e0b59: fistp    dword ptr [edi + 8]
e0b5c: fld      dword ptr [edx + 4]
e0b5f: fsub     dword ptr [0x1834b0]
e0b65: fistp    dword ptr [edi + 0xc]
e0b68: mov      eax, dword ptr [edi + 0xc]
e0b6b: cmp      eax, dword ptr [edi + 8]
e0b6e: jle      0xe0b8a
e0b70: fld      dword ptr [edi]
e0b72: fmul     dword ptr [0x1834b4]
e0b78: fld      dword ptr [edi + 4]
e0b7b: fmul     dword ptr [0x1834b4]
e0b81: fistp    dword ptr [edi + 4]
e0b84: fistp    dword ptr [edi]
e0b86: inc      ebp
e0b87: add      edi, 0x10
e0b8a: add      esi, 8
e0b8d: dec      ecx
e0b8e: jg       0xe0aab
e0b94: mov      edx, dword ptr [0x257d10]
e0b9a: or       ecx, ecx
e0b9c: je       0xe0aae
e0ba2: or       ebp, ebp
e0ba4: je       0xe0d10
e0baa: mov      dword ptr [0x257d14], ebp
e0bb0: mov      dword ptr [0x257d18], 0
e0bba: mov      esi, 0x257d1c
e0bbf: mov      ebp, dword ptr [0x257d14]
e0bc5: mov      eax, dword ptr [0x257d18]
e0bca: sub      ecx, ecx
e0bcc: cmp      dword ptr [esi + 8], eax
e0bcf: jg       0xe0be5
e0bd1: cmp      dword ptr [esi + 0xc], eax
e0bd4: jl       0xe0be5
e0bd6: mov      ebx, dword ptr [esi]
e0bd8: mov      dword ptr [ecx*4 + 0x257f9c], ebx
e0bdf: inc      ecx
e0be0: mov      ebx, dword ptr [esi + 4]
e0be3: add      dword ptr [esi], ebx
e0be5: add      esi, 0x10
e0be8: dec      ebp
e0be9: jne      0xe0bcc
e0beb: cmp      ecx, 1
e0bee: jle      0xe0cee
e0bf4: mov      eax, ecx
e0bf6: dec      eax
e0bf7: mov      esi, 0x257f9c
e0bfc: mov      ebp, eax
e0bfe: mov      edi, esi
e0c00: mov      eax, ebp
e0c02: mov      esi, edi
e0c04: mov      edx, dword ptr [esi]
e0c06: add      esi, 4
e0c09: cmp      dword ptr [esi], edx
e0c0b: jge      0xe0c12
e0c0d: xchg     dword ptr [esi], edx
e0c0f: mov      dword ptr [esi - 4], edx
e0c12: dec      eax
e0c13: jne      0xe0c04
e0c15: dec      ebp
e0c16: jne      0xe0c00
e0c18: mov      eax, dword ptr [0x257d18]
e0c1d: mov      ebx, dword ptr [eax*4 + 0x258064]
e0c24: mov      eax, dword ptr [eax*4 + 0x258518]
e0c2b: mov      dword ptr [0x25805c], ebx
e0c31: mov      dword ptr [0x258060], eax
e0c36: mov      esi, 0x257f9c
e0c3b: mov      ebp, dword ptr [0x25804c]
e0c41: mov      eax, dword ptr [esi]
e0c43: mov      ebx, dword ptr [esi + 4]
e0c46: add      esi, 8
e0c49: add      eax, 0x8000
e0c4e: sub      ebx, 0x8000
e0c54: sar      eax, 0x10
e0c57: sar      ebx, 0x10
e0c5a: cmp      eax, dword ptr [0x258060]
e0c60: jge      0xe0ce5
e0c66: cmp      ebx, dword ptr [0x25805c]
e0c6c: jle      0xe0ce5
e0c6e: cmp      eax, dword ptr [0x25805c]
e0c74: jg       0xe0c7b
e0c76: mov      eax, dword ptr [0x25805c]
e0c7b: cmp      ebx, dword ptr [0x258060]
e0c81: jl       0xe0c89
e0c83: mov      ebx, dword ptr [0x258060]
e0c89: sub      ebx, eax
e0c8b: dec      ebx
e0c8c: jle      0xe0ce5
e0c8e: add      eax, eax
e0c90: mov      edi, dword ptr [0x258044]
e0c96: add      edi, eax
e0c98: test     edi, 2
e0c9e: je       0xe0cb5
e0ca0: mov      ax, word ptr [edi]
e0ca3: shr      eax, 1
e0ca5: and      eax, 0x7bef7bef
e0caa: add      eax, ebp
e0cac: mov      word ptr [edi], ax
e0caf: add      edi, 2
e0cb2: dec      ebx
e0cb3: jle      0xe0ce5
e0cb5: mov      edx, ebx
e0cb7: shr      ebx, 1
e0cb9: je       0xe0cce
e0cbb: mov      eax, dword ptr [edi]
e0cbd: shr      eax, 1
e0cbf: and      eax, 0x7bef7bef
e0cc4: add      eax, ebp
e0cc6: mov      dword ptr [edi], eax
e0cc8: add      edi, 4
e0ccb: dec      ebx
e0ccc: jne      0xe0cbb
e0cce: test     edx, 1
e0cd4: je       0xe0ce5
e0cd6: mov      ax, word ptr [edi]
e0cd9: shr      eax, 1
e0cdb: and      eax, 0x7bef7bef
e0ce0: add      eax, ebp
e0ce2: mov      word ptr [edi], ax
e0ce5: sub      ecx, 2
e0ce8: jg       0xe0c41
e0cee: inc      dword ptr [0x257d18]
e0cf4: mov      eax, dword ptr [0x258048]
e0cf9: add      dword ptr [0x258044], eax
e0cff: mov      eax, dword ptr [0x257d18]
e0d04: cmp      eax, dword ptr [0x258054]
e0d0a: jne      0xe0bba
e0d10: fldcw    word ptr [0x257d0c]
e0d16: pop      ebp
e0d17: ret      
e0d18: push     ebp
e0d19: fnstcw   word ptr [0x257d0c]
e0d1f: mov      bp, word ptr [0x257d0c]
e0d26: or       ebp, 0xc00
e0d2c: mov      word ptr [0x257d0e], bp
e0d33: fldcw    word ptr [0x257d0e]
e0d39: lea      ebp, [ebx*2 - 1]
e0d40: mov      dword ptr [0x258050], ebp
e0d46: mov      dword ptr [0x258054], ebp
e0d4c: mov      dword ptr [0x258044], edi
e0d52: mov      dword ptr [0x258048], ecx
e0d58: mov      dword ptr [0x25804c], edx
e0d5e: fild     dword ptr [0x258054]
e0d64: fstp     dword ptr [0x258058]
e0d6a: cmp      dword ptr [0x1834b8], ebx
e0d70: je       0xe0d8c
e0d72: cmp      ebx, 0x96
e0d78: jg       0xe0fda
e0d7e: push     eax
e0d7f: mov      eax, ebx
e0d81: mov      dword ptr [0x1834b8], eax
e0d86: call     0xe09a4
e0d8b: pop      eax
e0d8c: mov      edi, 0x257d1c
e0d91: mov      dword ptr [0x257d10], esi
e0d97: mov      ecx, eax
e0d99: dec      ecx
e0d9a: sub      ebp, ebp
e0d9c: lea      edx, [esi + 8]
e0d9f: mov      ebx, esi
e0da1: fld      dword ptr [edx + 4]
e0da4: fcomp    dword ptr [ebx + 4]
e0da7: wait     
e0da8: fnstsw   ax
e0daa: sahf     
e0dab: ja       0xe0daf
e0dad: xchg     edx, ebx
e0daf: cmp      dword ptr [edx + 4], 0
e0db3: jl       0xe0e7b
e0db9: fld      dword ptr [ebx + 4]
e0dbc: fcomp    dword ptr [0x258058]
e0dc2: wait     
e0dc3: fnstsw   ax
e0dc5: sahf     
e0dc6: ja       0xe0e7b
e0dcc: fld      dword ptr [edx]
e0dce: fsub     dword ptr [ebx]
e0dd0: fld      dword ptr [edx + 4]
e0dd3: fsub     dword ptr [ebx + 4]
e0dd6: fdivp    st(1)
e0dd8: fstp     dword ptr [edi + 4]
e0ddb: cmp      dword ptr [ebx + 4], 0
e0ddf: jg       0xe0e26
e0de1: fld      dword ptr [0x1834b0]
e0de7: fsub     dword ptr [ebx + 4]
e0dea: fmul     dword ptr [edi + 4]
e0ded: fadd     dword ptr [ebx]
e0def: fstp     dword ptr [edi]
e0df1: fld      dword ptr [0x1834b0]
e0df7: fistp    dword ptr [edi + 8]
e0dfa: fld      dword ptr [edx + 4]
e0dfd: fsub     dword ptr [0x1834b0]
e0e03: fistp    dword ptr [edi + 0xc]
e0e06: mov      eax, dword ptr [edi + 0xc]
e0e09: cmp      eax, dword ptr [edi + 8]
e0e0c: jle      0xe0e7b
e0e0e: fld      dword ptr [edi]
e0e10: fmul     dword ptr [0x1834b4]
e0e16: fld      dword ptr [edi + 4]
e0e19: fmul     dword ptr [0x1834b4]
e0e1f: fistp    dword ptr [edi + 4]
e0e22: fistp    dword ptr [edi]
e0e24: jmp      0xe0e77
e0e26: fld      dword ptr [ebx + 4]
e0e29: fadd     dword ptr [0x1834b0]
e0e2f: frndint  
e0e31: fadd     dword ptr [0x1834b0]
e0e37: fsub     dword ptr [ebx + 4]
e0e3a: fmul     dword ptr [edi + 4]
e0e3d: fadd     dword ptr [ebx]
e0e3f: fstp     dword ptr [edi]
e0e41: fld      dword ptr [ebx + 4]
e0e44: fadd     dword ptr [0x1834b0]
e0e4a: fistp    dword ptr [edi + 8]
e0e4d: fld      dword ptr [edx + 4]
e0e50: fsub     dword ptr [0x1834b0]
e0e56: fistp    dword ptr [edi + 0xc]
e0e59: mov      eax, dword ptr [edi + 0xc]
e0e5c: cmp      eax, dword ptr [edi + 8]
e0e5f: jle      0xe0e7b
e0e61: fld      dword ptr [edi]
e0e63: fmul     dword ptr [0x1834b4]
e0e69: fld      dword ptr [edi + 4]
e0e6c: fmul     dword ptr [0x1834b4]
e0e72: fistp    dword ptr [edi + 4]
e0e75: fistp    dword ptr [edi]
e0e77: inc      ebp
e0e78: add      edi, 0x10
e0e7b: add      esi, 8
e0e7e: dec      ecx
e0e7f: jg       0xe0d9c
e0e85: mov      edx, dword ptr [0x257d10]
e0e8b: or       ecx, ecx
e0e8d: je       0xe0d9f
e0e93: or       ebp, ebp
e0e95: je       0xe0fda
e0e9b: mov      dword ptr [0x257d14], ebp
e0ea1: mov      dword ptr [0x257d18], 0
e0eab: mov      esi, 0x257d1c
e0eb0: mov      ebp, dword ptr [0x257d14]
e0eb6: mov      eax, dword ptr [0x257d18]
e0ebb: sub      ecx, ecx
e0ebd: cmp      dword ptr [esi + 8], eax
e0ec0: jg       0xe0ed6
e0ec2: cmp      dword ptr [esi + 0xc], eax
e0ec5: jl       0xe0ed6
e0ec7: mov      ebx, dword ptr [esi]
e0ec9: mov      dword ptr [ecx*4 + 0x257f9c], ebx
e0ed0: inc      ecx
e0ed1: mov      ebx, dword ptr [esi + 4]
e0ed4: add      dword ptr [esi], ebx
e0ed6: add      esi, 0x10
e0ed9: dec      ebp
e0eda: jne      0xe0ebd
e0edc: cmp      ecx, 1
e0edf: jle      0xe0fb8
e0ee5: mov      eax, ecx
e0ee7: dec      eax
e0ee8: mov      esi, 0x257f9c
e0eed: mov      ebp, eax
e0eef: mov      edi, esi
e0ef1: mov      eax, ebp
e0ef3: mov      esi, edi
e0ef5: mov      edx, dword ptr [esi]
e0ef7: add      esi, 4
e0efa: cmp      dword ptr [esi], edx
e0efc: jge      0xe0f03
e0efe: xchg     dword ptr [esi], edx
e0f00: mov      dword ptr [esi - 4], edx
e0f03: dec      eax
e0f04: jne      0xe0ef5
e0f06: dec      ebp
e0f07: jne      0xe0ef1
e0f09: mov      eax, dword ptr [0x257d18]
e0f0e: mov      ebx, dword ptr [eax*4 + 0x258064]
e0f15: mov      eax, dword ptr [eax*4 + 0x258518]
e0f1c: mov      dword ptr [0x25805c], ebx
e0f22: mov      dword ptr [0x258060], eax
e0f27: mov      esi, 0x257f9c
e0f2c: mov      ebp, dword ptr [0x25804c]
e0f32: mov      eax, dword ptr [esi]
e0f34: mov      ebx, dword ptr [esi + 4]
e0f37: add      esi, 8
e0f3a: add      eax, 0x8000
e0f3f: sub      ebx, 0x8000
e0f45: sar      eax, 0x10
e0f48: sar      ebx, 0x10
e0f4b: cmp      eax, dword ptr [0x258060]
e0f51: jge      0xe0faf
e0f53: cmp      ebx, dword ptr [0x25805c]
e0f59: jle      0xe0faf
e0f5b: cmp      eax, dword ptr [0x25805c]
e0f61: jg       0xe0f68
e0f63: mov      eax, dword ptr [0x25805c]
e0f68: cmp      ebx, dword ptr [0x258060]
e0f6e: jl       0xe0f76
e0f70: mov      ebx, dword ptr [0x258060]
e0f76: sub      ebx, eax
e0f78: dec      ebx
e0f79: jle      0xe0faf
e0f7b: add      eax, eax
e0f7d: mov      edi, dword ptr [0x258044]
e0f83: add      edi, eax
e0f85: test     edi, 2
e0f8b: je       0xe0f96
e0f8d: mov      word ptr [edi], bp
e0f90: add      edi, 2
e0f93: dec      ebx
e0f94: jle      0xe0faf
e0f96: mov      edx, ebx
e0f98: shr      ebx, 1
e0f9a: je       0xe0fa4
e0f9c: mov      dword ptr [edi], ebp
e0f9e: add      edi, 4
e0fa1: dec      ebx
e0fa2: jne      0xe0f9c
e0fa4: test     edx, 1
e0faa: je       0xe0faf
e0fac: mov      word ptr [edi], bp
e0faf: sub      ecx, 2
e0fb2: jg       0xe0f32
e0fb8: inc      dword ptr [0x257d18]
e0fbe: mov      eax, dword ptr [0x258048]
e0fc3: add      dword ptr [0x258044], eax
e0fc9: mov      eax, dword ptr [0x257d18]
e0fce: cmp      eax, dword ptr [0x258054]
e0fd4: jne      0xe0eab
e0fda: fldcw    word ptr [0x257d0c]
e0fe0: pop      ebp
e0fe1: ret      
e0fe2: add      byte ptr [eax], al
e0fe4: add      byte ptr [eax], al
e0fe6: add      byte ptr [eax], al
e0fe8: add      byte ptr [eax], al
e0fea: add      byte ptr [eax], al
e0fec: add      byte ptr [eax], al
e0fee: add      byte ptr [eax], al
e0ff0: mov      dword ptr [0x26518c], eax
e0ff5: mov      dword ptr [0x265190], ebx
e0ffb: mov      dword ptr [0x265194], ecx
e1001: mov      dword ptr [0x265198], edx
e1007: mov      dword ptr [0x26519c], edi
e100d: mov      dword ptr [0x2651ac], 0
e1017: ret      
e1018: push     ebp
e1019: sar      eax, 1
e101b: mov      dword ptr [0x265198], eax
e1020: mov      eax, dword ptr [edi]
e1022: mov      ebx, dword ptr [edi + 4]
e1025: mov      ecx, dword ptr [edi + 8]
e1028: sar      eax, 1
e102a: sar      ebx, 1
e102c: sar      ecx, 1
e102e: mov      dword ptr [0x2651a0], eax
e1033: mov      dword ptr [0x2651a4], ebx
e1039: mov      dword ptr [0x2651a8], ecx
e103f: cmp      dword ptr [0x265198], 0
e1046: jg       0xe1054
e1048: push     esi
e1049: call     0xe3105
e104e: mov      dword ptr [0x265198], eax
e1053: pop      esi
e1054: mov      eax, dword ptr [0x2651a0]
e1059: mov      ebx, dword ptr [0x2651a4]
e105f: mov      ecx, dword ptr [0x2651a8]
e1065: add      eax, dword ptr [esi]
e1067: add      ebx, dword ptr [esi + 4]
e106a: add      ecx, dword ptr [esi + 8]
e106d: mov      dword ptr [0x26518c], eax
e1072: mov      dword ptr [0x265190], ebx
e1078: mov      dword ptr [0x265194], ecx
e107e: mov      dword ptr [0x2651ac], 0
e1088: pop      ebp
e1089: ret      
e108a: push     ebp
e108b: mov      dword ptr [0x265324], 0
e1095: mov      dword ptr [0x265300], eax
e109a: mov      dword ptr [0x2652f8], edx
e10a0: mov      dword ptr [0x2652f4], ecx
e10a6: mov      dword ptr [0x2652fc], ebx
e10ac: push     edi
e10ad: test     eax, eax
e10af: jle      0xe1189
e10b5: sub      ebx, ebx
e10b7: mov      ecx, eax
e10b9: dec      ecx
e10ba: mov      edi, ecx
e10bc: sub      edi, ebx
e10be: sar      edi, 1
e10c0: je       0xe10e0
e10c2: add      edi, ebx
e10c4: mov      eax, edi
e10c6: imul     dword ptr [0x2652f8]
e10cc: mov      eax, dword ptr [esi + eax + 0x14]
e10d0: sub      eax, dword ptr [0x265190]
e10d6: jl       0xe10dc
e10d8: mov      ecx, edi
e10da: jmp      0xe10ba
e10dc: mov      ebx, edi
e10de: jmp      0xe10ba
e10e0: add      edi, ebx
e10e2: mov      eax, edi
e10e4: mov      ecx, eax
e10e6: mov      dword ptr [0x265308], ecx
e10ec: imul     dword ptr [0x2652f8]
e10f2: add      esi, eax
e10f4: mov      dword ptr [0x265304], esi
e10fa: mov      eax, dword ptr [esi + 0x14]
e10fd: sub      eax, dword ptr [0x265190]
e1103: jg       0xe1107
e1105: neg      eax
e1107: cmp      eax, dword ptr [0x2652f4]
e110d: jg       0xe1131
e110f: push     esi
e1110: push     ecx
e1111: mov      ebx, dword ptr [0x2652fc]
e1117: call     0xe122c
e111c: pop      ecx
e111d: pop      esi
e111e: test     eax, eax
e1120: je       0xe1128
e1122: mov      dword ptr [0x26530c], ecx
e1128: sub      esi, dword ptr [0x2652f8]
e112e: dec      ecx
e112f: jge      0xe10fa
e1131: mov      esi, dword ptr [0x265304]
e1137: mov      ecx, dword ptr [0x265308]
e113d: add      esi, dword ptr [0x2652f8]
e1143: inc      ecx
e1144: cmp      ecx, dword ptr [0x265300]
e114a: jge      0xe1189
e114c: mov      eax, dword ptr [esi + 0x14]
e114f: sub      eax, dword ptr [0x265190]
e1155: jg       0xe1159
e1157: neg      eax
e1159: cmp      eax, dword ptr [0x2652f4]
e115f: jg       0xe1189
e1161: push     esi
e1162: push     ecx
e1163: mov      ebx, dword ptr [0x2652fc]
e1169: call     0xe122c
e116e: pop      ecx
e116f: pop      esi
e1170: test     eax, eax
e1172: je       0xe117a
e1174: mov      dword ptr [0x26530c], ecx
e117a: add      esi, dword ptr [0x2652f8]
e1180: inc      ecx
e1181: cmp      ecx, dword ptr [0x265300]
e1187: jl       0xe114c
e1189: pop      edi
e118a: mov      eax, dword ptr [0x265324]
e118f: cmp      eax, 0
e1192: je       0xe119c
e1194: mov      ecx, dword ptr [0x26530c]
e119a: mov      dword ptr [edi], ecx
e119c: pop      ebp
e119d: ret      
e119e: push     ebp
e119f: mov      dword ptr [0x265324], 0
e11a9: push     edi
e11aa: test     eax, eax
e11ac: jle      0xe11ee
e11ae: mov      dword ptr [0x265314], edx
e11b4: imul     edx
e11b6: add      eax, esi
e11b8: mov      dword ptr [0x265310], eax
e11bd: mov      dword ptr [0x265318], ebx
e11c3: mov      dword ptr [0x26531c], esi
e11c9: push     esi
e11ca: mov      ebx, dword ptr [0x265318]
e11d0: call     0xe122c
e11d5: pop      esi
e11d6: test     eax, eax
e11d8: je       0xe11e0
e11da: mov      dword ptr [0x265320], esi
e11e0: add      esi, dword ptr [0x265314]
e11e6: cmp      esi, dword ptr [0x265310]
e11ec: jl       0xe11c9
e11ee: pop      edi
e11ef: mov      eax, dword ptr [0x265324]
e11f4: cmp      eax, 0
e11f7: je       0xe1213
e11f9: mov      eax, dword ptr [0x265320]
e11fe: sub      eax, dword ptr [0x26531c]
e1204: sub      edx, edx
e1206: div      dword ptr [0x265314]
e120c: mov      dword ptr [edi], eax
e120e: mov      eax, dword ptr [0x265324]
e1213: pop      ebp
e1214: ret      
e1215: push     ebp
e1216: mov      dword ptr [0x265324], 0
e1220: call     0xe122c
e1225: mov      eax, dword ptr [0x265324]
e122a: pop      ebp
e122b: ret      
e122c: mov      ebp, dword ptr [esi + 8]
e122f: mov      ebp, dword ptr [ebp*4 + 0x187b6c]
e1236: test     ebp, ebp
e1238: je       0xe13c7
e123e: test     word ptr [ebp + 0x20], 4
e1244: je       0xe12d6
e124a: mov      ecx, dword ptr [0x265198]
e1250: mov      eax, dword ptr [esi + 0x18]
e1253: mov      edi, dword ptr [0x265194]
e1259: add      eax, dword ptr [ebp + 0x14]
e125c: add      edi, ecx
e125e: cmp      eax, edi
e1260: jg       0xe13c7
e1266: mov      eax, dword ptr [esi + 0x18]
e1269: mov      edi, dword ptr [0x265194]
e126f: add      eax, dword ptr [ebp + 0x18]
e1272: sub      edi, ecx
e1274: cmp      eax, edi
e1276: jl       0xe13c7
e127c: mov      eax, dword ptr [esi + 0x14]
e127f: mov      edi, dword ptr [0x265190]
e1285: add      eax, dword ptr [ebp + 0xc]
e1288: add      edi, ecx
e128a: cmp      eax, edi
e128c: jg       0xe13c7
e1292: mov      eax, dword ptr [esi + 0x14]
e1295: mov      edi, dword ptr [0x265190]
e129b: add      eax, dword ptr [ebp + 0x10]
e129e: sub      edi, ecx
e12a0: cmp      eax, edi
e12a2: jl       0xe13c7
e12a8: mov      eax, dword ptr [esi + 0x10]
e12ab: mov      edi, dword ptr [0x26518c]
e12b1: add      eax, dword ptr [ebp + 4]
e12b4: add      edi, ecx
e12b6: cmp      eax, edi
e12b8: jg       0xe13c7
e12be: mov      eax, dword ptr [esi + 0x10]
e12c1: mov      edi, dword ptr [0x26518c]
e12c7: add      eax, dword ptr [ebp + 8]
e12ca: sub      edi, ecx
e12cc: cmp      eax, edi
e12ce: jl       0xe13c7
e12d4: jmp      0xe132b
e12d6: mov      ecx, dword ptr [0x265198]
e12dc: add      ecx, dword ptr [esi + 0xc]
e12df: mov      edx, ecx
e12e1: neg      edx
e12e3: mov      eax, dword ptr [0x265190]
e12e8: sub      eax, dword ptr [esi + 0x14]
e12eb: cmp      eax, ecx
e12ed: jg       0xe13c7
e12f3: cmp      eax, edx
e12f5: jl       0xe13c7
e12fb: mov      eax, dword ptr [0x26518c]
e1300: sub      eax, dword ptr [esi + 0x10]
e1303: cmp      eax, ecx
e1305: jg       0xe13c7
e130b: cmp      eax, edx
e130d: jl       0xe13c7
e1313: mov      eax, dword ptr [0x265194]
e1318: sub      eax, dword ptr [esi + 0x18]
e131b: cmp      eax, ecx
e131d: jg       0xe13c7
e1323: cmp      eax, edx
e1325: jl       0xe13c7
e132b: mov      ecx, dword ptr [0x265198]
e1331: add      ecx, dword ptr [esi + 0xc]
e1334: mov      dword ptr [0x1845a4], ebp
e133a: mov      dword ptr [0x1845a8], esi
e1340: mov      dword ptr [0x265180], ebx
e1346: mov      dword ptr [0x2651b0], ecx
e134c: cmp      dword ptr [0x265180], 0
e1353: je       0xe13cd
e1355: mov      esi, dword ptr [0x1845a8]
e135b: mov      eax, dword ptr [esi + 0x10]
e135e: mov      ebx, dword ptr [esi + 0x14]
e1361: mov      ecx, dword ptr [esi + 0x18]
e1364: mov      dword ptr [0x2651c0], eax
e1369: mov      dword ptr [0x2651c4], ebx
e136f: mov      dword ptr [0x2651c8], ecx
e1375: mov      dword ptr [0x184588], eax
e137a: mov      dword ptr [0x18458c], ebx
e1380: mov      dword ptr [0x184590], ecx
e1386: mov      esi, dword ptr [0x1845a4]
e138c: lea      esi, [esi + 0x2a]
e138f: cmp      dword ptr [esi], 0
e1392: je       0xe13c7
e1394: add      esi, dword ptr [esi]
e1396: movsx    ebx, word ptr [esi]
e1399: add      esi, 2
e139c: test     ebx, ebx
e139e: jl       0xe13b1
e13a0: push     esi
e13a1: mov      eax, dword ptr [esi]
e13a3: add      esi, eax
e13a5: call     dword ptr [ebx + 0x1845b0]
e13ab: pop      esi
e13ac: add      esi, 4
e13af: jmp      0xe1396
e13b1: mov      eax, dword ptr [esi]
e13b3: test     eax, eax
e13b5: je       0xe13c7
e13b7: add      eax, esi
e13b9: mov      dword ptr [0x265184], eax
e13be: add      esi, 4
e13c1: call     0xe13d8
e13c6: ret      
e13c7: mov      eax, 0
e13cc: ret      
e13cd: mov      eax, 1
e13d2: mov      dword ptr [0x265324], eax
e13d7: ret      
e13d8: mov      esi, dword ptr [0x265184]
e13de: mov      dword ptr [0x26532c], 0
e13e8: call     0xe13ee
e13ed: ret      
e13ee: movsx    eax, word ptr [esi]
e13f1: add      esi, 2
e13f4: test     eax, eax
e13f6: jge      0xe140f
e13f8: movsx    ebx, word ptr [esi + 6]
e13fc: add      ebx, esi
e13fe: add      esi, 8
e1401: push     ebx
e1402: call     0xe13ee
e1407: pop      esi
e1408: call     0xe13ee
e140d: jmp      0xe1434
e140f: mov      dword ptr [0x265328], eax
e1414: push     esi
e1415: call     0xe143a
e141a: pop      esi
e141b: test     eax, eax
e141d: je       0xe1424
e141f: mov      dword ptr [0x26532c], eax
e1424: sub      eax, eax
e1426: mov      ax, word ptr [esi + 8]
e142a: add      esi, eax
e142c: dec      dword ptr [0x265328]
e1432: jne      0xe1414
e1434: mov      eax, dword ptr [0x26532c]
e1439: ret      
e143a: push     esi
e143b: cmp      dword ptr [0x265180], 2
e1442: je       0xe1495
e1444: mov      eax, dword ptr [0x26518c]
e1449: mov      ebx, dword ptr [0x265190]
e144f: mov      ecx, dword ptr [0x265194]
e1455: mov      dword ptr [0x2651b4], eax
e145a: mov      dword ptr [0x2651b8], ebx
e1460: mov      dword ptr [0x2651bc], ecx
e1466: call     0xe1664
e146b: cmp      eax, dword ptr [0x265198]
e1471: jg       0xe1518
e1477: cmp      eax, dword ptr [0x26519c]
e147d: jl       0xe1518
e1483: mov      esi, dword ptr [esp]
e1486: call     0xe16ea
e148b: test     eax, eax
e148d: je       0xe1518
e1493: jmp      0xe14db
e1495: mov      eax, dword ptr [0x26518c]
e149a: mov      ebx, dword ptr [0x265190]
e14a0: mov      ecx, dword ptr [0x265194]
e14a6: mov      dword ptr [0x2651b4], eax
e14ab: mov      dword ptr [0x2651b8], ebx
e14b1: mov      dword ptr [0x2651bc], ecx
e14b7: call     0xe151f
e14bc: je       0xe1518
e14be: mov      dword ptr [0x2651b4], eax
e14c3: mov      dword ptr [0x2651b8], ebx
e14c9: mov      dword ptr [0x2651bc], ecx
e14cf: mov      esi, dword ptr [esp]
e14d2: call     0xe16ea
e14d7: test     eax, eax
e14d9: je       0xe1518
e14db: mov      eax, dword ptr [0x2651ac]
e14e0: cmp      eax, 0xa
e14e3: jge      0xe150c
e14e5: mov      esi, dword ptr [esp]
e14e8: mov      esi, dword ptr [esi + 4]
e14eb: mov      dword ptr [0x2651d8], esi
e14f1: imul     eax, eax, 0x1c
e14f4: mov      esi, 0x2651c0
e14f9: lea      edi, [eax + 0x2651dc]
e14ff: mov      ecx, 7
e1504: rep movsd dword ptr es:[edi], dword ptr [esi]
e1506: inc      dword ptr [0x2651ac]
e150c: mov      eax, 2
e1511: mov      dword ptr [0x265324], eax
e1516: pop      esi
e1517: ret      
e1518: mov      eax, 0
e151d: pop      esi
e151e: ret      
e151f: push     esi
e1520: movsx    eax, word ptr [esi + 2]
e1524: mov      edx, eax
e1526: test     eax, eax
e1528: jg       0xe152c
e152a: neg      eax
e152c: dec      eax
e152d: mov      esi, 0x26ccb4
e1532: add      eax, eax
e1534: lea      eax, [eax + eax*2]
e1537: add      esi, eax
e1539: movsx    eax, word ptr [esi]
e153c: movsx    ebx, word ptr [esi + 2]
e1540: movsx    ecx, word ptr [esi + 4]
e1544: test     edx, edx
e1546: jge      0xe154e
e1548: neg      eax
e154a: neg      ebx
e154c: neg      ecx
e154e: mov      dword ptr [0x2651cc], eax
e1553: mov      dword ptr [0x2651d0], ebx
e1559: mov      dword ptr [0x2651d4], ecx
e155f: pop      esi
e1560: mov      eax, dword ptr [0x2651a0]
e1565: imul     dword ptr [0x2651cc]
e156b: mov      ebp, eax
e156d: mov      ecx, edx
e156f: mov      eax, dword ptr [0x2651a4]
e1574: imul     dword ptr [0x2651d0]
e157a: add      ebp, eax
e157c: adc      ecx, edx
e157e: mov      eax, dword ptr [0x2651a8]
e1583: imul     dword ptr [0x2651d4]
e1589: add      eax, ebp
e158b: adc      edx, ecx
e158d: shrd     eax, edx, 0xe
e1591: fld1     
e1593: mov      dword ptr [0x26533c], eax
e1598: fild     dword ptr [0x26533c]
e159e: fdivp    st(1)
e15a0: mov      eax, dword ptr [0x2651b4]
e15a5: sub      eax, dword ptr [0x2651c0]
e15ab: imul     dword ptr [0x2651cc]
e15b1: mov      ebp, eax
e15b3: mov      ecx, edx
e15b5: mov      eax, dword ptr [0x2651b8]
e15ba: sub      eax, dword ptr [0x2651c4]
e15c0: imul     dword ptr [0x2651d0]
e15c6: add      ebp, eax
e15c8: adc      ecx, edx
e15ca: mov      eax, dword ptr [0x2651bc]
e15cf: sub      eax, dword ptr [0x2651c8]
e15d5: imul     dword ptr [0x2651d4]
e15db: add      eax, ebp
e15dd: adc      edx, ecx
e15df: shrd     eax, edx, 0xe
e15e3: add      eax, dword ptr [esi + 4]
e15e6: neg      eax
e15e8: mov      dword ptr [0x26533c], eax
e15ed: fild     dword ptr [0x26533c]
e15f3: fmulp    st(1)
e15f5: fst      dword ptr [0x26533c]
e15fb: mov      eax, dword ptr [0x26533c]
e1600: and      eax, 0x7fffffff
e1605: cmp      eax, 0x3f800000
e160a: jg       0xe165f
e160c: fild     dword ptr [0x2651a0]
e1612: fmul     st(1)
e1614: mov      eax, dword ptr [0x2651b4]
e1619: fistp    dword ptr [0x265330]
e161f: fild     dword ptr [0x2651a4]
e1625: fmul     st(1)
e1627: mov      ebx, dword ptr [0x2651b8]
e162d: fistp    dword ptr [0x265334]
e1633: fild     dword ptr [0x2651a8]
e1639: fmul     st(1)
e163b: mov      ecx, dword ptr [0x2651bc]
e1641: fistp    dword ptr [0x265338]
e1647: add      eax, dword ptr [0x265330]
e164d: add      ebx, dword ptr [0x265334]
e1653: add      ecx, dword ptr [0x265338]
e1659: fstp     st(0)
e165b: or       edx, 0xffffffff
e165e: ret      
e165f: fstp     st(0)
e1661: sub      edx, edx
e1663: ret      
e1664: movsx    eax, word ptr [esi + 2]
e1668: mov      edx, eax
e166a: test     eax, eax
e166c: jg       0xe1670
e166e: neg      eax
e1670: dec      eax
e1671: mov      edi, 0x26ccb4
e1676: add      eax, eax
e1678: lea      eax, [eax + eax*2]
e167b: add      edi, eax
e167d: movsx    eax, word ptr [edi]
e1680: movsx    ebx, word ptr [edi + 2]
e1684: movsx    ecx, word ptr [edi + 4]
e1688: test     edx, edx
e168a: jge      0xe1692
e168c: neg      eax
e168e: neg      ebx
e1690: neg      ecx
e1692: mov      dword ptr [0x2651cc], eax
e1697: mov      dword ptr [0x2651d0], ebx
e169d: mov      dword ptr [0x2651d4], ecx
e16a3: mov      eax, dword ptr [0x2651b4]
e16a8: sub      eax, dword ptr [0x2651c0]
e16ae: imul     dword ptr [0x2651cc]
e16b4: mov      ebp, eax
e16b6: mov      ecx, edx
e16b8: mov      eax, dword ptr [0x2651b8]
e16bd: sub      eax, dword ptr [0x2651c4]
e16c3: imul     dword ptr [0x2651d0]
e16c9: add      ebp, eax
e16cb: adc      ecx, edx
e16cd: mov      eax, dword ptr [0x2651bc]
e16d2: sub      eax, dword ptr [0x2651c8]
e16d8: imul     dword ptr [0x2651d4]
e16de: add      eax, ebp
e16e0: adc      edx, ecx
e16e2: shrd     eax, edx, 0xe
e16e6: add      eax, dword ptr [esi + 4]
e16e9: ret      
e16ea: push     esi
e16eb: mov      edi, 0x265364
e16f0: call     0xe188d
e16f5: pop      esi
e16f6: mov      eax, dword ptr [0x2651b4]
e16fb: add      eax, dword ptr [0x265198]
e1701: cmp      eax, dword ptr [0x26534c]
e1707: jl       0xe176e
e1709: mov      eax, dword ptr [0x2651b4]
e170e: sub      eax, dword ptr [0x265198]
e1714: cmp      eax, dword ptr [0x265358]
e171a: jg       0xe176e
e171c: mov      eax, dword ptr [0x2651b8]
e1721: add      eax, dword ptr [0x265198]
e1727: cmp      eax, dword ptr [0x265350]
e172d: jl       0xe176e
e172f: mov      eax, dword ptr [0x2651b8]
e1734: sub      eax, dword ptr [0x265198]
e173a: cmp      eax, dword ptr [0x26535c]
e1740: jg       0xe176e
e1742: mov      eax, dword ptr [0x2651bc]
e1747: add      eax, dword ptr [0x265198]
e174d: cmp      eax, dword ptr [0x265354]
e1753: jl       0xe176e
e1755: mov      eax, dword ptr [0x2651bc]
e175a: sub      eax, dword ptr [0x265198]
e1760: cmp      eax, dword ptr [0x265360]
e1766: jg       0xe176e
e1768: call     0xe1771
e176d: ret      
e176e: sub      eax, eax
e1770: ret      
e1771: mov      eax, dword ptr [0x2651cc]
e1776: mov      ebx, dword ptr [0x2651d0]
e177c: mov      ecx, dword ptr [0x2651d4]
e1782: test     eax, eax
e1784: jg       0xe1788
e1786: neg      eax
e1788: test     ebx, ebx
e178a: jg       0xe178e
e178c: neg      ebx
e178e: test     ecx, ecx
e1790: jg       0xe1794
e1792: neg      ecx
e1794: mov      esi, 0x265364
e1799: mov      ebp, dword ptr [esi]
e179b: add      esi, 4
e179e: cmp      ecx, eax
e17a0: jl       0xe17f3
e17a2: cmp      ecx, ebx
e17a4: jl       0xe17f3
e17a6: mov      edi, dword ptr [0x2651d4]
e17ac: sar      edi, 0x1f
e17af: mov      eax, dword ptr [esi]
e17b1: sub      eax, dword ptr [0x2651b4]
e17b7: mov      edx, dword ptr [esi + 0x10]
e17ba: sub      edx, dword ptr [0x2651b8]
e17c0: imul     edx
e17c2: mov      ecx, eax
e17c4: mov      ebx, edx
e17c6: mov      eax, dword ptr [esi + 0xc]
e17c9: sub      eax, dword ptr [0x2651b4]
e17cf: neg      eax
e17d1: mov      edx, dword ptr [esi + 4]
e17d4: sub      edx, dword ptr [0x2651b8]
e17da: imul     edx
e17dc: add      eax, ecx
e17de: adc      edx, ebx
e17e0: xor      edx, edi
e17e2: jge      0xe1886
e17e8: add      esi, 0xc
e17eb: dec      ebp
e17ec: jne      0xe17af
e17ee: jmp      0xe1889
e17f3: cmp      ebx, eax
e17f5: jl       0xe183f
e17f7: mov      edi, dword ptr [0x2651d0]
e17fd: sar      edi, 0x1f
e1800: not      edi
e1802: mov      eax, dword ptr [esi]
e1804: sub      eax, dword ptr [0x2651b4]
e180a: mov      edx, dword ptr [esi + 0x14]
e180d: sub      edx, dword ptr [0x2651bc]
e1813: imul     edx
e1815: mov      ecx, eax
e1817: mov      ebx, edx
e1819: mov      eax, dword ptr [esi + 0xc]
e181c: sub      eax, dword ptr [0x2651b4]
e1822: neg      eax
e1824: mov      edx, dword ptr [esi + 8]
e1827: sub      edx, dword ptr [0x2651bc]
e182d: imul     edx
e182f: add      eax, ecx
e1831: adc      edx, ebx
e1833: xor      edx, edi
e1835: jge      0xe1886
e1837: add      esi, 0xc
e183a: dec      ebp
e183b: jne      0xe1802
e183d: jmp      0xe1889
e183f: mov      edi, dword ptr [0x2651cc]
e1845: sar      edi, 0x1f
e1848: mov      eax, dword ptr [esi + 4]
e184b: sub      eax, dword ptr [0x2651b8]
e1851: mov      edx, dword ptr [esi + 0x14]
e1854: sub      edx, dword ptr [0x2651bc]
e185a: imul     edx
e185c: mov      ecx, eax
e185e: mov      ebx, edx
e1860: mov      eax, dword ptr [esi + 0x10]
e1863: sub      eax, dword ptr [0x2651b8]
e1869: neg      eax
e186b: mov      edx, dword ptr [esi + 8]
e186e: sub      edx, dword ptr [0x2651bc]
e1874: imul     edx
e1876: add      eax, ecx
e1878: adc      edx, ebx
e187a: xor      edx, edi
e187c: jge      0xe1886
e187e: add      esi, 0xc
e1881: dec      ebp
e1882: jne      0xe1848
e1884: jmp      0xe1889
e1886: sub      eax, eax
e1888: ret      
e1889: or       eax, 0xffffffff
e188c: ret      
e188d: mov      edx, esi
e188f: sub      ebp, ebp
e1891: mov      bp, word ptr [edx + 0xc]
e1895: add      edx, 0xe
e1898: mov      dword ptr [edi], ebp
e189a: add      edi, 4
e189d: mov      eax, 0x7fffffff
e18a2: mov      dword ptr [0x26534c], eax
e18a7: mov      dword ptr [0x265350], eax
e18ac: mov      dword ptr [0x265354], eax
e18b1: neg      eax
e18b3: mov      dword ptr [0x265358], eax
e18b8: mov      dword ptr [0x26535c], eax
e18bd: mov      dword ptr [0x265360], eax
e18c2: push     edi
e18c3: sub      eax, eax
e18c5: mov      ax, word ptr [edx]
e18c8: add      edx, 2
e18cb: lea      eax, [eax + eax*2]
e18ce: lea      esi, [eax*4 + 0x267e8c]
e18d5: mov      eax, dword ptr [esi]
e18d7: mov      ebx, dword ptr [esi + 4]
e18da: mov      ecx, dword ptr [esi + 8]
e18dd: cmp      eax, dword ptr [0x26534c]
e18e3: jg       0xe18ea
e18e5: mov      dword ptr [0x26534c], eax
e18ea: cmp      ebx, dword ptr [0x265350]
e18f0: jg       0xe18f8
e18f2: mov      dword ptr [0x265350], ebx
e18f8: cmp      ecx, dword ptr [0x265354]
e18fe: jg       0xe1906
e1900: mov      dword ptr [0x265354], ecx
e1906: cmp      eax, dword ptr [0x265358]
e190c: jl       0xe1913
e190e: mov      dword ptr [0x265358], eax
e1913: cmp      ebx, dword ptr [0x26535c]
e1919: jl       0xe1921
e191b: mov      dword ptr [0x26535c], ebx
e1921: cmp      ecx, dword ptr [0x265360]
e1927: jl       0xe192f
e1929: mov      dword ptr [0x265360], ecx
e192f: mov      dword ptr [edi], eax
e1931: mov      dword ptr [edi + 4], ebx
e1934: mov      dword ptr [edi + 8], ecx
e1937: add      edi, 0xc
e193a: dec      ebp
e193b: jne      0xe18c3
e193d: pop      esi
e193e: movsd    dword ptr es:[edi], dword ptr [esi]
e193f: movsd    dword ptr es:[edi], dword ptr [esi]
e1940: movsd    dword ptr es:[edi], dword ptr [esi]
e1941: ret      
e1942: int3     
e1943: sub      eax, eax
e1945: idiv     eax
e1947: ret      
e1948: push     ebp
e1949: mov      esi, 0x2651dc
e194e: mov      ebp, dword ptr [0x2651ac]
e1954: test     ebp, ebp
e1956: je       0xe1992
e1958: mov      eax, dword ptr [esi + 0xc]
e195b: mov      dword ptr [edi], eax
e195d: imul     dword ptr [esi]
e195f: mov      ebx, eax
e1961: mov      ecx, edx
e1963: mov      eax, dword ptr [esi + 0x10]
e1966: mov      dword ptr [edi + 4], eax
e1969: imul     dword ptr [esi + 4]
e196c: add      ebx, eax
e196e: adc      ecx, edx
e1970: mov      eax, dword ptr [esi + 0x14]
e1973: mov      dword ptr [edi + 8], eax
e1976: imul     dword ptr [esi + 8]
e1979: add      eax, ebx
e197b: adc      edx, ecx
e197d: shrd     eax, edx, 0xe
e1981: neg      eax
e1983: add      eax, dword ptr [esi + 0x18]
e1986: mov      dword ptr [edi + 0xc], eax
e1989: add      esi, 0x1c
e198c: add      edi, 0x10
e198f: dec      ebp
e1990: jne      0xe1958
e1992: mov      eax, dword ptr [0x2651ac]
e1997: pop      ebp
e1998: ret      
e1999: push     ebp
e199a: mov      eax, dword ptr [esi]
e199c: imul     dword ptr [ebx]
e199e: mov      ebp, eax
e19a0: mov      ecx, edx
e19a2: mov      eax, dword ptr [esi + 4]
e19a5: imul     dword ptr [ebx + 4]
e19a8: add      ebp, eax
e19aa: adc      ecx, edx
e19ac: mov      eax, dword ptr [esi + 8]
e19af: imul     dword ptr [ebx + 8]
e19b2: add      eax, ebp
e19b4: adc      edx, ecx
e19b6: shrd     eax, edx, 0xe
e19ba: add      eax, dword ptr [ebx + 0xc]
e19bd: neg      eax
e19bf: mov      ebp, eax
e19c1: imul     dword ptr [ebx]
e19c3: shrd     eax, edx, 0xe
e19c7: add      eax, dword ptr [esi]
e19c9: mov      dword ptr [edi], eax
e19cb: mov      eax, ebp
e19cd: imul     dword ptr [ebx + 4]
e19d0: shrd     eax, edx, 0xe
e19d4: add      eax, dword ptr [esi + 4]
e19d7: mov      dword ptr [edi + 4], eax
e19da: mov      eax, ebp
e19dc: imul     dword ptr [ebx + 8]
e19df: shrd     eax, edx, 0xe
e19e3: add      eax, dword ptr [esi + 8]
e19e6: mov      dword ptr [edi + 8], eax
e19e9: pop      ebp
e19ea: ret      
e19eb: push     ebp
e19ec: mov      dword ptr [0x265494], eax
e19f1: mov      dword ptr [0x265498], ebx
e19f7: mov      ebp, ecx
e19f9: dec      ebp
e19fa: sub      edi, edi
e19fc: push     esi
e19fd: mov      eax, dword ptr [esi]
e19ff: mov      ebx, dword ptr [esi + 4]
e1a02: mov      ecx, dword ptr [esi + 8]
e1a05: mov      edx, dword ptr [esi + 0xc]
e1a08: cmp      ebx, edx
e1a0a: jle      0xe1a0f
e1a0c: xchg     ecx, eax
e1a0d: xchg     edx, ebx
e1a0f: sub      ebx, dword ptr [0x265498]
e1a15: jge      0xe1a47
e1a17: sub      edx, dword ptr [0x265498]
e1a1d: jl       0xe1a47
e1a1f: sub      eax, dword ptr [0x265494]
e1a25: jge      0xe1a31
e1a27: sub      ecx, dword ptr [0x265494]
e1a2d: jge      0xe1a39
e1a2f: jmp      0xe1a47
e1a31: sub      ecx, dword ptr [0x265494]
e1a37: jge      0xe1a46
e1a39: imul     edx
e1a3b: xchg     ecx, eax
e1a3c: xchg     ebx, edx
e1a3e: imul     edx
e1a40: sub      ecx, eax
e1a42: sbb      ebx, edx
e1a44: jl       0xe1a47
e1a46: inc      edi
e1a47: add      esi, 8
e1a4a: dec      ebp
e1a4b: jg       0xe19fd
e1a4d: jl       0xe1a5c
e1a4f: mov      eax, dword ptr [esi]
e1a51: mov      ebx, dword ptr [esi + 4]
e1a54: pop      esi
e1a55: mov      ecx, dword ptr [esi]
e1a57: mov      edx, dword ptr [esi + 4]
e1a5a: jmp      0xe1a08
e1a5c: mov      eax, edi
e1a5e: and      eax, 1
e1a61: pop      ebp
e1a62: ret      
e1a63: add      byte ptr [eax], al
e1a65: add      byte ptr [eax], al
e1a67: add      byte ptr [eax], al
e1a69: add      byte ptr [eax], al
e1a6b: add      byte ptr [eax], al
e1a6d: add      byte ptr [eax], al
e1a6f: add      byte ptr [ebp - 0x75], dl
e1a72: insb     byte ptr es:[edi], dx
e1a73: and      al, 0xc
e1a75: mov      dword ptr [0x185540], ebp
e1a7b: mov      ebp, dword ptr [esp + 8]
e1a7f: cmp      dword ptr [0x185534], ebp
e1a85: jne      0xe1a97
e1a87: cmp      dword ptr [0x18552c], eax
e1a8d: jne      0xe1a97
e1a8f: cmp      dword ptr [0x185530], ebx
e1a95: je       0xe1ad9
e1a97: mov      dword ptr [0x18552c], eax
e1a9c: mov      dword ptr [0x185530], ebx
e1aa2: mov      dword ptr [0x185534], ebp
e1aa8: imul     ebx, edi
e1aab: lea      eax, [ebx + eax*2]
e1aae: add      eax, ebp
e1ab0: mov      dword ptr [0x185538], eax
e1ab5: fild     dword ptr [0x18552c]
e1abb: fadd     dword ptr [0x1855c4]
e1ac1: fstp     dword ptr [0x1855c8]
e1ac7: fild     dword ptr [0x185530]
e1acd: fadd     dword ptr [0x1855c4]
e1ad3: fstp     dword ptr [0x1855cc]
e1ad9: cmp      dword ptr [0x185564], ecx
e1adf: jne      0xe1afe
e1ae1: cmp      dword ptr [0x185568], edx
e1ae7: jne      0xe1afe
e1ae9: cmp      dword ptr [0x185574], esi
e1aef: jne      0xe1afe
e1af1: cmp      dword ptr [0x185548], edi
e1af7: jne      0xe1afe
e1af9: jmp      0xe1c44
e1afe: mov      dword ptr [0x185564], ecx
e1b04: mov      dword ptr [0x185568], edx
e1b0a: mov      dword ptr [0x185574], esi
e1b10: mov      dword ptr [0x185548], edi
e1b16: fild     dword ptr [0x185574]
e1b1c: fstp     dword ptr [0x185578]
e1b22: fld1     
e1b24: fdiv     dword ptr [0x185578]
e1b2a: fstp     dword ptr [0x18557c]
e1b30: fld      qword ptr [0x184374]
e1b36: fdiv     dword ptr [0x185578]
e1b3c: fstp     dword ptr [0x185590]
e1b42: fld1     
e1b44: fdiv     dword ptr [0x185588]
e1b4a: fstp     dword ptr [0x18558c]
e1b50: fld      dword ptr [0x185578]
e1b56: fdiv     dword ptr [0x185588]
e1b5c: fstp     dword ptr [0x185580]
e1b62: fild     dword ptr [0x185564]
e1b68: fstp     dword ptr [0x18556c]
e1b6e: fild     dword ptr [0x185568]
e1b74: fstp     dword ptr [0x185570]
e1b7a: lea      ebp, [ecx - 1]
e1b7d: mov      dword ptr [0x18554c], ebp
e1b83: lea      ebp, [edx - 1]
e1b86: mov      dword ptr [0x185550], ebp
e1b8c: sar      ecx, 1
e1b8e: sar      edx, 1
e1b90: mov      dword ptr [0x185554], ecx
e1b96: mov      dword ptr [0x185558], edx
e1b9c: fild     dword ptr [0x185554]
e1ba2: fstp     dword ptr [0x18555c]
e1ba8: fild     dword ptr [0x185558]
e1bae: fstp     dword ptr [0x185560]
e1bb4: fild     dword ptr [0x185554]
e1bba: fmul     st(0)
e1bbc: fild     dword ptr [0x185574]
e1bc2: fmul     st(0)
e1bc4: faddp    st(1)
e1bc6: fsqrt    
e1bc8: fild     dword ptr [0x185574]
e1bce: fdivp    st(1)
e1bd0: fmul     qword ptr [0x18436c]
e1bd6: fistp    dword ptr [0x1855ac]
e1bdc: inc      dword ptr [0x1855ac]
e1be2: fild     dword ptr [0x185558]
e1be8: fmul     st(0)
e1bea: fild     dword ptr [0x185574]
e1bf0: fmul     st(0)
e1bf2: faddp    st(1)
e1bf4: fsqrt    
e1bf6: fild     dword ptr [0x185574]
e1bfc: fdivp    st(1)
e1bfe: fmul     qword ptr [0x18436c]
e1c04: fistp    dword ptr [0x1855b0]
e1c0a: inc      dword ptr [0x1855b0]
e1c10: fild     dword ptr [0x185554]
e1c16: fild     dword ptr [0x185574]
e1c1c: fdivp    st(1)
e1c1e: fmul     qword ptr [0x18436c]
e1c24: fistp    dword ptr [0x1855b4]
e1c2a: fild     dword ptr [0x185558]
e1c30: fild     dword ptr [0x185574]
e1c36: fdivp    st(1)
e1c38: fmul     qword ptr [0x18436c]
e1c3e: fistp    dword ptr [0x1855b8]
e1c44: pop      ebp
e1c45: ret      
e1c46: pushal   
e1c47: call     0xe48e7
e1c4c: call     0xe48ea
e1c51: call     0xe1cca
e1c56: mov      eax, 0x7fffffff
e1c5b: call     0xe1c74
e1c60: popal    
e1c61: ret      
e1c62: mov      dword ptr [0x1855bc], eax
e1c67: fild     dword ptr [0x1855bc]
e1c6d: fstp     dword ptr [0x1855c0]
e1c73: ret      
e1c74: mov      dword ptr [0x185584], eax
e1c79: fild     dword ptr [0x185584]
e1c7f: fstp     dword ptr [0x185588]
e1c85: fld1     
e1c87: fdiv     dword ptr [0x185588]
e1c8d: fstp     dword ptr [0x18558c]
e1c93: fld      dword ptr [0x185578]
e1c99: fdiv     dword ptr [0x185588]
e1c9f: fstp     dword ptr [0x185580]
e1ca5: ret      
e1ca6: mov      dword ptr [0x1855a0], eax
e1cab: mov      dword ptr [0x1855a4], ebx
e1cb1: mov      dword ptr [0x1855a8], ecx
e1cb7: mov      dword ptr [0x185594], edx
e1cbd: mov      dword ptr [0x185598], esi
e1cc3: mov      dword ptr [0x18559c], edi
e1cc9: ret      
e1cca: push     eax
e1ccb: wait     
e1ccc: fninit   
e1cce: fnstcw   word ptr [0x18437c]
e1cd4: mov      ax, word ptr [0x18437c]
e1cda: and      ax, 0xfcff
e1cde: or       ax, 0
e1ce2: and      ax, 0xf3ff
e1ce6: or       ax, 0xc00
e1cea: and      ax, 0xffc0
e1cee: or       ax, 0x3f
e1cf2: mov      word ptr [0x18437e], ax
e1cf8: pop      eax
e1cf9: ret      
e1cfa: push     edx
e1cfb: mov      edx, dword ptr [0x2dbbf4]
e1d01: mov      dword ptr [eax], edx
e1d03: mov      edx, dword ptr [0x2dbbf8]
e1d09: mov      dword ptr [ebx], edx
e1d0b: mov      edx, dword ptr [0x2dbbfc]
e1d11: mov      dword ptr [ecx], edx
e1d13: pop      edx
e1d14: ret      
e1d15: mov      ecx, dword ptr [0x29203c]
e1d1b: sub      ecx, eax
e1d1d: mov      dword ptr [ebx], ecx
e1d1f: ret      
e1d20: sar      ecx, 1
e1d22: jae      0xe1d42
e1d24: mov      ax, word ptr [esi]
e1d27: mov      bx, word ptr [esi]
e1d2a: add      esi, 2
e1d2d: and      eax, 0xffc0ffc0
e1d32: and      ebx, 0x1f001f
e1d38: shr      eax, 1
e1d3a: or       eax, ebx
e1d3c: mov      word ptr [edi], ax
e1d3f: add      edi, 2
e1d42: mov      eax, dword ptr [esi]
e1d44: mov      ebx, dword ptr [esi]
e1d46: add      esi, 4
e1d49: and      eax, 0xffc0ffc0
e1d4e: and      ebx, 0x1f001f
e1d54: shr      eax, 1
e1d56: or       eax, ebx
e1d58: mov      dword ptr [edi], eax
e1d5a: add      edi, 4
e1d5d: dec      ecx
e1d5e: jne      0xe1d42
e1d60: ret      
e1d61: sar      ecx, 1
e1d63: jae      0xe1d83
e1d65: mov      ax, word ptr [esi]
e1d68: mov      bx, word ptr [esi]
e1d6b: add      esi, 2
e1d6e: and      eax, 0xffe0ffe0
e1d73: and      ebx, 0x1f001f
e1d79: add      eax, eax
e1d7b: or       eax, ebx
e1d7d: mov      word ptr [edi], ax
e1d80: add      edi, 2
e1d83: mov      eax, dword ptr [esi]
e1d85: mov      ebx, dword ptr [esi]
e1d87: add      esi, 4
e1d8a: and      eax, 0xffe0ffe0
e1d8f: and      ebx, 0x1f001f
e1d95: add      eax, eax
e1d97: or       eax, ebx
e1d99: mov      dword ptr [edi], eax
e1d9b: add      edi, 4
e1d9e: dec      ecx
e1d9f: jne      0xe1d83
e1da1: ret      
e1da2: add      byte ptr [eax], al
e1da4: add      byte ptr [eax], al
e1da6: add      byte ptr [eax], al
e1da8: add      byte ptr [eax], al
e1daa: add      byte ptr [eax], al
e1dac: add      byte ptr [eax], al
e1dae: add      byte ptr [eax], al
e1db0: mov      edi, 0x1843b4
e1db5: movsd    dword ptr es:[edi], dword ptr [esi]
e1db6: movsd    dword ptr es:[edi], dword ptr [esi]
e1db7: movsd    dword ptr es:[edi], dword ptr [esi]
e1db8: mov      esi, ebx
e1dba: mov      edi, 0x1843cc
e1dbf: mov      ecx, 9
e1dc4: rep movsd dword ptr es:[edi], dword ptr [esi]
e1dc6: ret      
e1dc7: sub      eax, eax
e1dc9: mov      ax, word ptr [esi]
e1dcc: add      esi, 2
e1dcf: mov      dword ptr [0x18457c], eax
e1dd4: test     eax, eax
e1dd6: je       0xe1e9a
e1ddc: mov      ebx, dword ptr [0x184584]
e1de2: mov      ecx, dword ptr [0x184568]
e1de8: lea      edi, [ecx*4 + 0x26bd10]
e1def: shl      eax, 2
e1df2: add      eax, edi
e1df4: mov      dword ptr [0x265efc], eax
e1df9: movsx    eax, word ptr [esi]
e1dfc: imul     dword ptr [ebx]
e1dfe: mov      ecx, eax
e1e00: mov      ebp, edx
e1e02: movsx    eax, word ptr [esi + 2]
e1e06: imul     dword ptr [ebx + 0xc]
e1e09: add      ecx, eax
e1e0b: adc      ebp, edx
e1e0d: movsx    eax, word ptr [esi + 4]
e1e11: imul     dword ptr [ebx + 0x18]
e1e14: add      eax, ecx
e1e16: adc      edx, ebp
e1e18: shrd     eax, edx, 0xe
e1e1c: push     eax
e1e1d: movsx    eax, word ptr [esi]
e1e20: imul     dword ptr [ebx + 4]
e1e23: mov      ecx, eax
e1e25: mov      ebp, edx
e1e27: movsx    eax, word ptr [esi + 2]
e1e2b: imul     dword ptr [ebx + 0x10]
e1e2e: add      ecx, eax
e1e30: adc      ebp, edx
e1e32: movsx    eax, word ptr [esi + 4]
e1e36: imul     dword ptr [ebx + 0x1c]
e1e39: add      eax, ecx
e1e3b: adc      edx, ebp
e1e3d: shrd     eax, edx, 0xe
e1e41: push     eax
e1e42: movsx    eax, word ptr [esi]
e1e45: imul     dword ptr [ebx + 8]
e1e48: mov      ecx, eax
e1e4a: mov      ebp, edx
e1e4c: movsx    eax, word ptr [esi + 2]
e1e50: imul     dword ptr [ebx + 0x14]
e1e53: add      ecx, eax
e1e55: adc      ebp, edx
e1e57: movsx    eax, word ptr [esi + 4]
e1e5b: imul     dword ptr [ebx + 0x20]
e1e5e: add      eax, ecx
e1e60: adc      edx, ebp
e1e62: shrd     eax, edx, 0xe
e1e66: add      esi, 6
e1e69: imul     dword ptr [0x184590]
e1e6f: mov      ebp, eax
e1e71: mov      ecx, edx
e1e73: pop      eax
e1e74: imul     dword ptr [0x18458c]
e1e7a: add      ebp, eax
e1e7c: adc      ecx, edx
e1e7e: pop      eax
e1e7f: imul     dword ptr [0x184588]
e1e85: add      eax, ebp
e1e87: adc      edx, ecx
e1e89: shrd     eax, edx, 0xe
e1e8d: stosd    dword ptr es:[edi], eax
e1e8e: cmp      dword ptr [0x265efc], edi
e1e94: jne      0xe1df9
e1e9a: ret      
e1e9b: sub      eax, eax
e1e9d: mov      ax, word ptr [esi]
e1ea0: add      esi, 2
e1ea3: mov      dword ptr [0x184574], eax
e1ea8: test     eax, eax
e1eaa: je       0xe1f19
e1eac: mov      ebx, dword ptr [0x184584]
e1eb2: mov      ecx, dword ptr [0x18456c]
e1eb8: lea      edi, [ecx + ecx + 0x26e428]
e1ebf: push     eax
e1ec0: push     edi
e1ec1: call     0xe24fb
e1ec6: pop      edi
e1ec7: pop      eax
e1ec8: mov      esi, edi
e1eca: mov      ebp, eax
e1ecc: lodsw    ax, word ptr [esi]
e1ece: imul     word ptr [0x184534]
e1ed5: mov      ecx, eax
e1ed7: mov      ebx, edx
e1ed9: lodsw    ax, word ptr [esi]
e1edb: imul     word ptr [0x184538]
e1ee2: add      cx, ax
e1ee5: adc      ebx, edx
e1ee7: lodsw    ax, word ptr [esi]
e1ee9: imul     word ptr [0x18453c]
e1ef0: add      ax, cx
e1ef3: adc      edx, ebx
e1ef5: add      esi, 2
e1ef8: shrd     ax, dx, 0xe
e1efd: test     ax, ax
e1f00: jge      0xe1f04
e1f02: sub      eax, eax
e1f04: add      eax, 0x300
e1f09: cmp      ax, 0x3fff
e1f0d: jle      0xe1f14
e1f0f: mov      eax, 0x3fff
e1f14: stosw    word ptr es:[edi], ax
e1f16: dec      ebp
e1f17: jne      0xe1ecc
e1f19: ret      
e1f1a: sub      eax, eax
e1f1c: mov      ax, word ptr [esi]
e1f1f: add      esi, 2
e1f22: mov      dword ptr [0x184580], eax
e1f27: mov      ecx, dword ptr [0x184570]
e1f2d: lea      edi, [ecx*4 + 0x26ebfc]
e1f34: lea      eax, [edi + eax*4]
e1f37: mov      dword ptr [0x265efc], eax
e1f3c: mov      ebx, 0x184438
e1f41: mov      eax, dword ptr [ebx]
e1f43: imul     dword ptr [esi]
e1f45: mov      ecx, eax
e1f47: mov      ebp, edx
e1f49: mov      eax, dword ptr [ebx + 0xc]
e1f4c: imul     dword ptr [esi + 4]
e1f4f: add      ecx, eax
e1f51: adc      ebp, edx
e1f53: mov      eax, dword ptr [ebx + 0x18]
e1f56: imul     dword ptr [esi + 8]
e1f59: add      eax, ecx
e1f5b: adc      edx, ebp
e1f5d: shrd     eax, edx, 0xe
e1f61: mov      dword ptr [0x184398], eax
e1f66: mov      eax, dword ptr [ebx + 4]
e1f69: imul     dword ptr [esi]
e1f6b: mov      ecx, eax
e1f6d: mov      ebp, edx
e1f6f: mov      eax, dword ptr [ebx + 0x10]
e1f72: imul     dword ptr [esi + 4]
e1f75: add      ecx, eax
e1f77: adc      ebp, edx
e1f79: mov      eax, dword ptr [ebx + 0x1c]
e1f7c: imul     dword ptr [esi + 8]
e1f7f: add      eax, ecx
e1f81: adc      edx, ebp
e1f83: shrd     eax, edx, 0xe
e1f87: mov      dword ptr [0x18439c], eax
e1f8c: mov      eax, dword ptr [ebx + 8]
e1f8f: imul     dword ptr [esi]
e1f91: mov      ecx, eax
e1f93: mov      ebp, edx
e1f95: mov      eax, dword ptr [ebx + 0x14]
e1f98: imul     dword ptr [esi + 4]
e1f9b: add      ecx, eax
e1f9d: adc      ebp, edx
e1f9f: mov      eax, dword ptr [ebx + 0x20]
e1fa2: imul     dword ptr [esi + 8]
e1fa5: add      eax, ecx
e1fa7: adc      edx, ebp
e1fa9: shrd     eax, edx, 0xe
e1fad: mov      dword ptr [0x1843a0], eax
e1fb2: push     esi
e1fb3: push     edi
e1fb4: mov      eax, dword ptr [0x184398]
e1fb9: mov      ebx, dword ptr [0x18439c]
e1fbf: neg      ebx
e1fc1: call     0xe315f
e1fc6: and      eax, 0xfff
e1fcb: shl      eax, 2
e1fce: mov      edi, dword ptr [esp]
e1fd1: mov      word ptr [edi], ax
e1fd4: mov      eax, dword ptr [0x1843a0]
e1fd9: mov      ebx, dword ptr [0x18439c]
e1fdf: neg      ebx
e1fe1: call     0xe315f
e1fe6: and      eax, 0xfff
e1feb: shl      eax, 2
e1fee: mov      edi, dword ptr [esp]
e1ff1: mov      word ptr [edi + 2], ax
e1ff5: pop      edi
e1ff6: pop      esi
e1ff7: add      edi, 4
e1ffa: add      esi, 0xc
e1ffd: cmp      dword ptr [0x265efc], edi
e2003: jne      0xe1f3c
e2009: ret      
e200a: ret      
e200b: mov      ax, word ptr [esi]
e200e: imul     word ptr [ebx]
e2011: mov      ecx, eax
e2013: mov      ebp, edx
e2015: mov      ax, word ptr [esi + 2]
e2019: imul     word ptr [ebx + 0xc]
e201d: add      cx, ax
e2020: adc      ebp, edx
e2022: mov      ax, word ptr [esi + 4]
e2026: imul     word ptr [ebx + 0x18]
e202a: add      ax, cx
e202d: adc      edx, ebp
e202f: shrd     ax, dx, 0xe
e2034: push     eax
e2035: mov      ax, word ptr [esi]
e2038: imul     word ptr [ebx + 4]
e203c: mov      ecx, eax
e203e: mov      ebp, edx
e2040: mov      ax, word ptr [esi + 2]
e2044: imul     word ptr [ebx + 0x10]
e2048: add      cx, ax
e204b: adc      ebp, edx
e204d: mov      ax, word ptr [esi + 4]
e2051: imul     word ptr [ebx + 0x1c]
e2055: add      ax, cx
e2058: adc      edx, ebp
e205a: shrd     ax, dx, 0xe
e205f: push     eax
e2060: lodsw    ax, word ptr [esi]
e2062: imul     word ptr [ebx + 8]
e2066: mov      ecx, eax
e2068: mov      ebp, edx
e206a: lodsw    ax, word ptr [esi]
e206c: imul     word ptr [ebx + 0x14]
e2070: add      cx, ax
e2073: adc      ebp, edx
e2075: lodsw    ax, word ptr [esi]
e2077: imul     word ptr [ebx + 0x20]
e207b: add      ax, cx
e207e: adc      edx, ebp
e2080: shrd     ax, dx, 0xe
e2085: mov      ecx, eax
e2087: pop      ebx
e2088: pop      eax
e2089: ret      
e208a: mov      eax, dword ptr [ebx]
e208c: imul     dword ptr [esi]
e208e: mov      ecx, eax
e2090: mov      ebp, edx
e2092: mov      eax, dword ptr [ebx + 0xc]
e2095: imul     dword ptr [esi + 4]
e2098: add      ecx, eax
e209a: adc      ebp, edx
e209c: mov      eax, dword ptr [ebx + 0x18]
e209f: imul     dword ptr [esi + 8]
e20a2: add      eax, ecx
e20a4: adc      edx, ebp
e20a6: shrd     eax, edx, 0xe
e20aa: push     eax
e20ab: mov      eax, dword ptr [ebx + 4]
e20ae: imul     dword ptr [esi]
e20b0: mov      ecx, eax
e20b2: mov      ebp, edx
e20b4: mov      eax, dword ptr [ebx + 0x10]
e20b7: imul     dword ptr [esi + 4]
e20ba: add      ecx, eax
e20bc: adc      ebp, edx
e20be: mov      eax, dword ptr [ebx + 0x1c]
e20c1: imul     dword ptr [esi + 8]
e20c4: add      eax, ecx
e20c6: adc      edx, ebp
e20c8: shrd     eax, edx, 0xe
e20cc: push     eax
e20cd: mov      eax, dword ptr [ebx + 8]
e20d0: imul     dword ptr [esi]
e20d2: mov      ecx, eax
e20d4: mov      ebp, edx
e20d6: mov      eax, dword ptr [ebx + 0x14]
e20d9: imul     dword ptr [esi + 4]
e20dc: add      ecx, eax
e20de: adc      ebp, edx
e20e0: mov      eax, dword ptr [ebx + 0x20]
e20e3: imul     dword ptr [esi + 8]
e20e6: add      eax, ecx
e20e8: adc      edx, ebp
e20ea: shrd     eax, edx, 0xe
e20ee: mov      ecx, eax
e20f0: pop      ebx
e20f1: pop      eax
e20f2: ret      
e20f3: mov      eax, dword ptr [ebx]
e20f5: imul     dword ptr [esi]
e20f7: mov      ecx, eax
e20f9: mov      ebp, edx
e20fb: mov      eax, dword ptr [ebx + 4]
e20fe: imul     dword ptr [esi + 4]
e2101: add      ecx, eax
e2103: adc      ebp, edx
e2105: mov      eax, dword ptr [ebx + 8]
e2108: imul     dword ptr [esi + 8]
e210b: add      eax, ecx
e210d: adc      edx, ebp
e210f: shrd     eax, edx, 0xe
e2113: push     eax
e2114: mov      eax, dword ptr [ebx + 0xc]
e2117: imul     dword ptr [esi]
e2119: mov      ecx, eax
e211b: mov      ebp, edx
e211d: mov      eax, dword ptr [ebx + 0x10]
e2120: imul     dword ptr [esi + 4]
e2123: add      ecx, eax
e2125: adc      ebp, edx
e2127: mov      eax, dword ptr [ebx + 0x14]
e212a: imul     dword ptr [esi + 8]
e212d: add      eax, ecx
e212f: adc      edx, ebp
e2131: shrd     eax, edx, 0xe
e2135: push     eax
e2136: mov      eax, dword ptr [ebx + 0x18]
e2139: imul     dword ptr [esi]
e213b: mov      ecx, eax
e213d: mov      ebp, edx
e213f: mov      eax, dword ptr [ebx + 0x1c]
e2142: imul     dword ptr [esi + 4]
e2145: add      ecx, eax
e2147: adc      ebp, edx
e2149: mov      eax, dword ptr [ebx + 0x20]
e214c: imul     dword ptr [esi + 8]
e214f: add      eax, ecx
e2151: adc      edx, ebp
e2153: shrd     eax, edx, 0xe
e2157: mov      ecx, eax
e2159: pop      ebx
e215a: pop      eax
e215b: ret      
e215c: push     ebp
e215d: mov      eax, dword ptr [ebx]
e215f: imul     dword ptr [esi]
e2161: mov      ecx, eax
e2163: mov      ebp, edx
e2165: mov      eax, dword ptr [ebx + 0xc]
e2168: imul     dword ptr [esi + 4]
e216b: add      ecx, eax
e216d: adc      ebp, edx
e216f: mov      eax, dword ptr [ebx + 0x18]
e2172: imul     dword ptr [esi + 8]
e2175: add      eax, ecx
e2177: adc      edx, ebp
e2179: shrd     eax, edx, 0xe
e217d: mov      dword ptr [edi], eax
e217f: mov      eax, dword ptr [ebx + 4]
e2182: imul     dword ptr [esi]
e2184: mov      ecx, eax
e2186: mov      ebp, edx
e2188: mov      eax, dword ptr [ebx + 0x10]
e218b: imul     dword ptr [esi + 4]
e218e: add      ecx, eax
e2190: adc      ebp, edx
e2192: mov      eax, dword ptr [ebx + 0x1c]
e2195: imul     dword ptr [esi + 8]
e2198: add      eax, ecx
e219a: adc      edx, ebp
e219c: shrd     eax, edx, 0xe
e21a0: mov      dword ptr [edi + 4], eax
e21a3: mov      eax, dword ptr [ebx + 8]
e21a6: imul     dword ptr [esi]
e21a8: mov      ecx, eax
e21aa: mov      ebp, edx
e21ac: mov      eax, dword ptr [ebx + 0x14]
e21af: imul     dword ptr [esi + 4]
e21b2: add      ecx, eax
e21b4: adc      ebp, edx
e21b6: mov      eax, dword ptr [ebx + 0x20]
e21b9: imul     dword ptr [esi + 8]
e21bc: add      eax, ecx
e21be: adc      edx, ebp
e21c0: shrd     eax, edx, 0xe
e21c4: mov      dword ptr [edi + 8], eax
e21c7: pop      ebp
e21c8: ret      
e21c9: push     ebp
e21ca: mov      eax, dword ptr [esi]
e21cc: sub      eax, dword ptr [ecx]
e21ce: mov      dword ptr [0x265e80], eax
e21d3: mov      eax, dword ptr [esi + 4]
e21d6: sub      eax, dword ptr [ecx + 4]
e21d9: mov      dword ptr [0x265e84], eax
e21de: mov      eax, dword ptr [esi + 8]
e21e1: sub      eax, dword ptr [ecx + 8]
e21e4: mov      dword ptr [0x265e88], eax
e21e9: mov      eax, dword ptr [edx]
e21eb: mov      dword ptr [0x265e8c], eax
e21f0: mov      eax, dword ptr [edx + 4]
e21f3: mov      dword ptr [0x265e90], eax
e21f8: mov      eax, dword ptr [edx + 8]
e21fb: mov      dword ptr [0x265e94], eax
e2200: mov      esi, 0x265e80
e2205: mov      eax, dword ptr [ebx + 8]
e2208: imul     dword ptr [esi]
e220a: mov      ecx, eax
e220c: mov      ebp, edx
e220e: mov      eax, dword ptr [ebx + 0x14]
e2211: imul     dword ptr [esi + 4]
e2214: add      ecx, eax
e2216: adc      ebp, edx
e2218: mov      eax, dword ptr [ebx + 0x20]
e221b: imul     dword ptr [esi + 8]
e221e: add      eax, ecx
e2220: adc      edx, ebp
e2222: shrd     eax, edx, 0xe
e2226: push     eax
e2227: mov      eax, dword ptr [ebx]
e2229: imul     dword ptr [esi]
e222b: mov      ecx, eax
e222d: mov      ebp, edx
e222f: mov      eax, dword ptr [ebx + 0xc]
e2232: imul     dword ptr [esi + 4]
e2235: add      ecx, eax
e2237: adc      ebp, edx
e2239: mov      eax, dword ptr [ebx + 0x18]
e223c: imul     dword ptr [esi + 8]
e223f: add      eax, ecx
e2241: adc      edx, ebp
e2243: shrd     eax, edx, 0xe
e2247: push     eax
e2248: mov      eax, dword ptr [ebx + 4]
e224b: imul     dword ptr [esi]
e224d: mov      ecx, eax
e224f: mov      ebp, edx
e2251: mov      eax, dword ptr [ebx + 0x10]
e2254: imul     dword ptr [esi + 4]
e2257: add      ecx, eax
e2259: adc      ebp, edx
e225b: mov      eax, dword ptr [ebx + 0x1c]
e225e: imul     dword ptr [esi + 8]
e2261: add      eax, ecx
e2263: adc      edx, ebp
e2265: shrd     eax, edx, 0xe
e2269: mov      ebx, eax
e226b: add      ebx, dword ptr [0x265e90]
e2271: cmp      ebx, dword ptr [0x185574]
e2277: jle      0xe22b7
e2279: mov      dword ptr [0x265e98], ebx
e227f: pop      eax
e2280: add      eax, dword ptr [0x265e8c]
e2286: imul     dword ptr [0x185574]
e228c: idiv     ebx
e228e: add      eax, dword ptr [0x185554]
e2294: mov      dword ptr [edi], eax
e2296: pop      eax
e2297: add      eax, dword ptr [0x265e94]
e229d: imul     dword ptr [0x185574]
e22a3: idiv     ebx
e22a5: neg      eax
e22a7: add      eax, dword ptr [0x185558]
e22ad: mov      dword ptr [edi + 4], eax
e22b0: mov      eax, 1
e22b5: pop      ebp
e22b6: ret      
e22b7: add      esp, 8
e22ba: sub      eax, eax
e22bc: pop      ebp
e22bd: ret      
e22be: cmp      dword ptr [0x184584], 0x1843cc
e22c8: je       0xe23d4
e22ce: mov      eax, dword ptr [0x184584]
e22d3: mov      ebx, 0x265ea8
e22d8: call     0xe336b
e22dd: sub      eax, eax
e22df: mov      ax, word ptr [esi]
e22e2: add      esi, 2
e22e5: mov      dword ptr [0x184578], eax
e22ea: mov      ecx, dword ptr [0x184564]
e22f0: add      ecx, ecx
e22f2: lea      edx, [ecx*8 + 0x267e8c]
e22f9: lea      edi, [ecx*4 + 0x265f48]
e2300: mov      ebx, 0x265ea8
e2305: fild     dword ptr [0x184588]
e230b: fstp     dword ptr [0x265e9c]
e2311: fild     dword ptr [0x18458c]
e2317: fstp     dword ptr [0x265ea0]
e231d: fild     dword ptr [0x184590]
e2323: fstp     dword ptr [0x265ea4]
e2329: mov      eax, dword ptr [0x185574]
e232e: mov      ecx, dword ptr [0x184578]
e2334: fild     dword ptr [esi + 8]
e2337: fild     dword ptr [esi + 4]
e233a: fild     dword ptr [esi]
e233c: fld      dword ptr [ebx]
e233e: fmul     st(1)
e2340: fld      dword ptr [ebx + 0xc]
e2343: fmul     st(3)
e2345: fld      dword ptr [ebx + 0x18]
e2348: fmul     st(5)
e234a: faddp    st(1)
e234c: faddp    st(1)
e234e: fadd     dword ptr [0x265e9c]
e2354: fst      dword ptr [edx]
e2356: fld      dword ptr [ebx + 4]
e2359: fmul     st(2)
e235b: fld      dword ptr [ebx + 0x10]
e235e: fmul     st(4)
e2360: fld      dword ptr [ebx + 0x1c]
e2363: fmul     st(6)
e2365: faddp    st(1)
e2367: faddp    st(1)
e2369: fadd     dword ptr [0x265ea0]
e236f: fst      dword ptr [edx + 4]
e2372: fld      dword ptr [ebx + 8]
e2375: fmul     st(3)
e2377: fld      dword ptr [ebx + 0x14]
e237a: fmul     st(5)
e237c: fld      dword ptr [ebx + 0x20]
e237f: fmul     st(7)
e2381: faddp    st(1)
e2383: faddp    st(1)
e2385: fadd     dword ptr [0x265ea4]
e238b: fst      dword ptr [edx + 8]
e238e: cmp      dword ptr [edx + 4], eax
e2391: jl       0xe23b7
e2393: fld1     
e2395: fdiv     st(2)
e2397: fst      dword ptr [edx + 0xc]
e239a: fmul     dword ptr [0x185578]
e23a0: fld      st(0)
e23a2: fmul     st(4)
e23a4: fadd     dword ptr [0x18555c]
e23aa: fstp     dword ptr [edi]
e23ac: fmul     st(1)
e23ae: fsubr    dword ptr [0x185560]
e23b4: fstp     dword ptr [edi + 4]
e23b7: fstp     st(0)
e23b9: fstp     st(0)
e23bb: fstp     st(0)
e23bd: fstp     st(0)
e23bf: fstp     st(0)
e23c1: fstp     st(0)
e23c3: add      esi, 0xc
e23c6: add      edx, 0x10
e23c9: add      edi, 8
e23cc: dec      ecx
e23cd: jne      0xe2334
e23d3: ret      
e23d4: sub      eax, eax
e23d6: mov      ax, word ptr [esi]
e23d9: add      esi, 2
e23dc: mov      dword ptr [0x184578], eax
e23e1: mov      ecx, dword ptr [0x184564]
e23e7: add      ecx, ecx
e23e9: lea      edx, [ecx*8 + 0x267e8c]
e23f0: lea      edi, [ecx*4 + 0x265f48]
e23f7: mov      ebp, dword ptr [0x1845a8]
e23fd: mov      eax, dword ptr [ebp + 0x10]
e2400: sub      eax, dword ptr [0x1843b4]
e2406: mov      dword ptr [0x265ecc], eax
e240b: fild     dword ptr [0x265ecc]
e2411: mov      eax, dword ptr [ebp + 0x14]
e2414: sub      eax, dword ptr [0x1843b8]
e241a: fstp     dword ptr [0x265ecc]
e2420: mov      dword ptr [0x265ed0], eax
e2425: fild     dword ptr [0x265ed0]
e242b: mov      eax, dword ptr [ebp + 0x18]
e242e: sub      eax, dword ptr [0x1843bc]
e2434: fstp     dword ptr [0x265ed0]
e243a: mov      dword ptr [0x265ed4], eax
e243f: fild     dword ptr [0x265ed4]
e2445: fstp     dword ptr [0x265ed4]
e244b: mov      ebx, 0x1843f0
e2450: mov      eax, dword ptr [0x185574]
e2455: mov      ecx, dword ptr [0x184578]
e245b: fild     dword ptr [esi + 8]
e245e: fadd     dword ptr [0x265ed4]
e2464: fild     dword ptr [esi + 4]
e2467: fadd     dword ptr [0x265ed0]
e246d: fild     dword ptr [esi]
e246f: fadd     dword ptr [0x265ecc]
e2475: fld      dword ptr [ebx]
e2477: fmul     st(1)
e2479: fld      dword ptr [ebx + 0xc]
e247c: fmul     st(3)
e247e: fld      dword ptr [ebx + 0x18]
e2481: fmul     st(5)
e2483: faddp    st(1)
e2485: faddp    st(1)
e2487: fst      dword ptr [edx]
e2489: fld      dword ptr [ebx + 4]
e248c: fmul     st(2)
e248e: fld      dword ptr [ebx + 0x10]
e2491: fmul     st(4)
e2493: fld      dword ptr [ebx + 0x1c]
e2496: fmul     st(6)
e2498: faddp    st(1)
e249a: faddp    st(1)
e249c: fst      dword ptr [edx + 4]
e249f: fld      dword ptr [ebx + 8]
e24a2: fmul     st(3)
e24a4: fld      dword ptr [ebx + 0x14]
e24a7: fmul     st(5)
e24a9: fld      dword ptr [ebx + 0x20]
e24ac: fmul     st(7)
e24ae: faddp    st(1)
e24b0: faddp    st(1)
e24b2: fst      dword ptr [edx + 8]
e24b5: cmp      dword ptr [edx + 4], eax
e24b8: jl       0xe24de
e24ba: fld1     
e24bc: fdiv     st(2)
e24be: fst      dword ptr [edx + 0xc]
e24c1: fmul     dword ptr [0x185578]
e24c7: fld      st(0)
e24c9: fmul     st(4)
e24cb: fadd     dword ptr [0x18555c]
e24d1: fstp     dword ptr [edi]
e24d3: fmul     st(1)
e24d5: fsubr    dword ptr [0x185560]
e24db: fstp     dword ptr [edi + 4]
e24de: fstp     st(0)
e24e0: fstp     st(0)
e24e2: fstp     st(0)
e24e4: fstp     st(0)
e24e6: fstp     st(0)
e24e8: fstp     st(0)
e24ea: add      esi, 0xc
e24ed: add      edx, 0x10
e24f0: add      edi, 8
e24f3: dec      ecx
e24f4: jne      0xe245b
e24fa: ret      
e24fb: shl      eax, 4
e24fe: add      eax, edi
e2500: mov      dword ptr [0x265efc], eax
e2505: mov      ax, word ptr [esi]
e2508: imul     word ptr [ebx]
e250b: mov      ecx, eax
e250d: mov      ebp, edx
e250f: mov      ax, word ptr [esi + 2]
e2513: imul     word ptr [ebx + 0xc]
e2517: add      cx, ax
e251a: adc      ebp, edx
e251c: mov      ax, word ptr [esi + 4]
e2520: imul     word ptr [ebx + 0x18]
e2524: add      ax, cx
e2527: adc      edx, ebp
e2529: shrd     ax, dx, 0xe
e252e: movsx    eax, ax
e2531: stosd    dword ptr es:[edi], eax
e2532: mov      ax, word ptr [esi]
e2535: imul     word ptr [ebx + 4]
e2539: mov      ecx, eax
e253b: mov      ebp, edx
e253d: mov      ax, word ptr [esi + 2]
e2541: imul     word ptr [ebx + 0x10]
e2545: add      cx, ax
e2548: adc      ebp, edx
e254a: mov      ax, word ptr [esi + 4]
e254e: imul     word ptr [ebx + 0x1c]
e2552: add      ax, cx
e2555: adc      edx, ebp
e2557: shrd     ax, dx, 0xe
e255c: movsx    eax, ax
e255f: stosd    dword ptr es:[edi], eax
e2560: mov      ax, word ptr [esi]
e2563: imul     word ptr [ebx + 8]
e2567: mov      ecx, eax
e2569: mov      ebp, edx
e256b: mov      ax, word ptr [esi + 2]
e256f: imul     word ptr [ebx + 0x14]
e2573: add      cx, ax
e2576: adc      ebp, edx
e2578: mov      ax, word ptr [esi + 4]
e257c: imul     word ptr [ebx + 0x20]
e2580: add      ax, cx
e2583: adc      edx, ebp
e2585: shrd     ax, dx, 0xe
e258a: movsx    eax, ax
e258d: stosd    dword ptr es:[edi], eax
e258e: add      edi, 4
e2591: add      esi, 6
e2594: cmp      dword ptr [0x265efc], edi
e259a: jne      0xe2505
e25a0: ret      
e25a1: shl      eax, 4
e25a4: add      eax, edi
e25a6: mov      dword ptr [0x265efc], eax
e25ab: mov      eax, dword ptr [ebx]
e25ad: imul     dword ptr [esi]
e25af: mov      ecx, eax
e25b1: mov      ebp, edx
e25b3: mov      eax, dword ptr [ebx + 0xc]
e25b6: imul     dword ptr [esi + 4]
e25b9: add      ecx, eax
e25bb: adc      ebp, edx
e25bd: mov      eax, dword ptr [ebx + 0x18]
e25c0: imul     dword ptr [esi + 8]
e25c3: add      eax, ecx
e25c5: adc      edx, ebp
e25c7: shrd     eax, edx, 0xe
e25cb: stosd    dword ptr es:[edi], eax
e25cc: mov      eax, dword ptr [ebx + 4]
e25cf: imul     dword ptr [esi]
e25d1: mov      ecx, eax
e25d3: mov      ebp, edx
e25d5: mov      eax, dword ptr [ebx + 0x10]
e25d8: imul     dword ptr [esi + 4]
e25db: add      ecx, eax
e25dd: adc      ebp, edx
e25df: mov      eax, dword ptr [ebx + 0x1c]
e25e2: imul     dword ptr [esi + 8]
e25e5: add      eax, ecx
e25e7: adc      edx, ebp
e25e9: shrd     eax, edx, 0xe
e25ed: stosd    dword ptr es:[edi], eax
e25ee: mov      eax, dword ptr [ebx + 8]
e25f1: imul     dword ptr [esi]
e25f3: mov      ecx, eax
e25f5: mov      ebp, edx
e25f7: mov      eax, dword ptr [ebx + 0x14]
e25fa: imul     dword ptr [esi + 4]
e25fd: add      ecx, eax
e25ff: adc      ebp, edx
e2601: mov      eax, dword ptr [ebx + 0x20]
e2604: imul     dword ptr [esi + 8]
e2607: add      eax, ecx
e2609: adc      edx, ebp
e260b: shrd     eax, edx, 0xe
e260f: stosd    dword ptr es:[edi], eax
e2610: add      edi, 4
e2613: add      esi, 0xc
e2616: cmp      dword ptr [0x265efc], edi
e261c: jne      0xe25ab
e261e: ret      
e261f: sub      eax, eax
e2621: mov      ax, word ptr [esi]
e2624: add      esi, 2
e2627: mov      dword ptr [0x184578], eax
e262c: mov      ecx, dword ptr [0x184564]
e2632: lea      ecx, [ecx + ecx*2]
e2635: shl      ecx, 2
e2638: lea      edi, [ecx + 0x267e8c]
e263e: mov      ebx, dword ptr [0x184584]
e2644: lea      eax, [eax + eax*2]
e2647: shl      eax, 2
e264a: add      eax, edi
e264c: mov      dword ptr [0x265efc], eax
e2651: cmp      ebx, 0
e2654: je       0xe26e2
e265a: mov      eax, dword ptr [ebx]
e265c: imul     dword ptr [esi]
e265e: mov      ecx, eax
e2660: mov      ebp, edx
e2662: mov      eax, dword ptr [ebx + 0xc]
e2665: imul     dword ptr [esi + 4]
e2668: add      ecx, eax
e266a: adc      ebp, edx
e266c: mov      eax, dword ptr [ebx + 0x18]
e266f: imul     dword ptr [esi + 8]
e2672: add      eax, ecx
e2674: adc      edx, ebp
e2676: shrd     eax, edx, 0xe
e267a: add      eax, dword ptr [0x184588]
e2680: stosd    dword ptr es:[edi], eax
e2681: mov      eax, dword ptr [ebx + 4]
e2684: imul     dword ptr [esi]
e2686: mov      ecx, eax
e2688: mov      ebp, edx
e268a: mov      eax, dword ptr [ebx + 0x10]
e268d: imul     dword ptr [esi + 4]
e2690: add      ecx, eax
e2692: adc      ebp, edx
e2694: mov      eax, dword ptr [ebx + 0x1c]
e2697: imul     dword ptr [esi + 8]
e269a: add      eax, ecx
e269c: adc      edx, ebp
e269e: shrd     eax, edx, 0xe
e26a2: add      eax, dword ptr [0x18458c]
e26a8: stosd    dword ptr es:[edi], eax
e26a9: mov      eax, dword ptr [ebx + 8]
e26ac: imul     dword ptr [esi]
e26ae: mov      ecx, eax
e26b0: mov      ebp, edx
e26b2: mov      eax, dword ptr [ebx + 0x14]
e26b5: imul     dword ptr [esi + 4]
e26b8: add      ecx, eax
e26ba: adc      ebp, edx
e26bc: mov      eax, dword ptr [ebx + 0x20]
e26bf: imul     dword ptr [esi + 8]
e26c2: add      eax, ecx
e26c4: adc      edx, ebp
e26c6: shrd     eax, edx, 0xe
e26ca: add      eax, dword ptr [0x184590]
e26d0: stosd    dword ptr es:[edi], eax
e26d1: add      esi, 0xc
e26d4: cmp      dword ptr [0x265efc], edi
e26da: jne      0xe265a
e26e0: jmp      0xe2712
e26e2: mov      eax, dword ptr [esi]
e26e4: mov      ebx, dword ptr [esi + 4]
e26e7: mov      ecx, dword ptr [esi + 8]
e26ea: add      eax, dword ptr [0x184588]
e26f0: add      ebx, dword ptr [0x18458c]
e26f6: add      ecx, dword ptr [0x184590]
e26fc: mov      dword ptr [edi], eax
e26fe: mov      dword ptr [edi + 4], ebx
e2701: mov      dword ptr [edi + 8], ecx
e2704: add      edi, 0xc
e2707: add      esi, 0xc
e270a: cmp      dword ptr [0x265efc], edi
e2710: jne      0xe26e2
e2712: ret      
e2713: cmp      dword ptr [0x184584], 0
e271a: je       0xe27ce
e2720: sub      eax, eax
e2722: mov      ax, word ptr [esi]
e2725: add      esi, 2
e2728: mov      dword ptr [0x18457c], eax
e272d: mov      ecx, dword ptr [0x184568]
e2733: lea      ecx, [ecx + ecx*2]
e2736: shl      ecx, 1
e2738: lea      edi, [ecx + 0x26ccb4]
e273e: mov      ebx, dword ptr [0x184584]
e2744: lea      eax, [eax + eax*2]
e2747: shl      eax, 1
e2749: add      eax, edi
e274b: mov      dword ptr [0x265efc], eax
e2750: movsx    eax, word ptr [esi]
e2753: imul     dword ptr [ebx]
e2755: mov      ecx, eax
e2757: mov      ebp, edx
e2759: movsx    eax, word ptr [esi + 2]
e275d: imul     dword ptr [ebx + 0xc]
e2760: add      ecx, eax
e2762: adc      ebp, edx
e2764: movsx    eax, word ptr [esi + 4]
e2768: imul     dword ptr [ebx + 0x18]
e276b: add      eax, ecx
e276d: adc      edx, ebp
e276f: shrd     eax, edx, 0xe
e2773: stosw    word ptr es:[edi], ax
e2775: movsx    eax, word ptr [esi]
e2778: imul     dword ptr [ebx + 4]
e277b: mov      ecx, eax
e277d: mov      ebp, edx
e277f: movsx    eax, word ptr [esi + 2]
e2783: imul     dword ptr [ebx + 0x10]
e2786: add      ecx, eax
e2788: adc      ebp, edx
e278a: movsx    eax, word ptr [esi + 4]
e278e: imul     dword ptr [ebx + 0x1c]
e2791: add      eax, ecx
e2793: adc      edx, ebp
e2795: shrd     eax, edx, 0xe
e2799: stosw    word ptr es:[edi], ax
e279b: movsx    eax, word ptr [esi]
e279e: imul     dword ptr [ebx + 8]
e27a1: mov      ecx, eax
e27a3: mov      ebp, edx
e27a5: movsx    eax, word ptr [esi + 2]
e27a9: imul     dword ptr [ebx + 0x14]
e27ac: add      ecx, eax
e27ae: adc      ebp, edx
e27b0: movsx    eax, word ptr [esi + 4]
e27b4: imul     dword ptr [ebx + 0x20]
e27b7: add      eax, ecx
e27b9: adc      edx, ebp
e27bb: shrd     eax, edx, 0xe
e27bf: stosw    word ptr es:[edi], ax
e27c1: add      esi, 6
e27c4: cmp      dword ptr [0x265efc], edi
e27ca: jne      0xe2750
e27cc: jmp      0xe27f7
e27ce: sub      eax, eax
e27d0: mov      ax, word ptr [esi]
e27d3: add      esi, 2
e27d6: mov      dword ptr [0x18457c], eax
e27db: mov      ecx, dword ptr [0x184568]
e27e1: lea      ecx, [ecx + ecx*2]
e27e4: shl      ecx, 1
e27e6: lea      edi, [ecx + 0x26ccb4]
e27ec: lea      ecx, [eax + eax*2]
e27ef: shr      ecx, 1
e27f1: rep movsd dword ptr es:[edi], dword ptr [esi]
e27f3: jae      0xe27f7
e27f5: movsw    word ptr es:[edi], word ptr [esi]
e27f7: ret      
e27f8: shl      eax, 4
e27fb: add      eax, edi
e27fd: mov      dword ptr [0x265efc], eax
e2802: mov      eax, dword ptr [ebx]
e2804: imul     dword ptr [esi]
e2806: mov      ecx, eax
e2808: mov      ebp, edx
e280a: mov      eax, dword ptr [ebx + 0xc]
e280d: imul     dword ptr [esi + 4]
e2810: add      ecx, eax
e2812: adc      ebp, edx
e2814: mov      eax, dword ptr [ebx + 0x18]
e2817: imul     dword ptr [esi + 8]
e281a: add      eax, ecx
e281c: adc      edx, ebp
e281e: shrd     eax, edx, 0xe
e2822: add      eax, dword ptr [0x184588]
e2828: stosd    dword ptr es:[edi], eax
e2829: mov      eax, dword ptr [ebx + 4]
e282c: imul     dword ptr [esi]
e282e: mov      ecx, eax
e2830: mov      ebp, edx
e2832: mov      eax, dword ptr [ebx + 0x10]
e2835: imul     dword ptr [esi + 4]
e2838: add      ecx, eax
e283a: adc      ebp, edx
e283c: mov      eax, dword ptr [ebx + 0x1c]
e283f: imul     dword ptr [esi + 8]
e2842: add      eax, ecx
e2844: adc      edx, ebp
e2846: shrd     eax, edx, 0xe
e284a: add      eax, dword ptr [0x18458c]
e2850: stosd    dword ptr es:[edi], eax
e2851: mov      eax, dword ptr [ebx + 8]
e2854: imul     dword ptr [esi]
e2856: mov      ecx, eax
e2858: mov      ebp, edx
e285a: mov      eax, dword ptr [ebx + 0x14]
e285d: imul     dword ptr [esi + 4]
e2860: add      ecx, eax
e2862: adc      ebp, edx
e2864: mov      eax, dword ptr [ebx + 0x20]
e2867: imul     dword ptr [esi + 8]
e286a: add      eax, ecx
e286c: adc      edx, ebp
e286e: shrd     eax, edx, 0xe
e2872: add      eax, dword ptr [0x184590]
e2878: stosd    dword ptr es:[edi], eax
e2879: add      edi, 4
e287c: add      esi, 0xc
e287f: cmp      dword ptr [0x265efc], edi
e2885: jne      0xe2802
e288b: ret      
e288c: shl      eax, 4
e288f: add      eax, edi
e2891: mov      dword ptr [0x265efc], eax
e2896: mov      ebp, dword ptr [0x1845a8]
e289c: mov      eax, dword ptr [ebp + 0x10]
e289f: sub      eax, dword ptr [0x1843b4]
e28a5: mov      dword ptr [0x265ed8], eax
e28aa: mov      eax, dword ptr [ebp + 0x14]
e28ad: sub      eax, dword ptr [0x1843b8]
e28b3: mov      dword ptr [0x265edc], eax
e28b8: mov      eax, dword ptr [ebp + 0x18]
e28bb: sub      eax, dword ptr [0x1843bc]
e28c1: mov      dword ptr [0x265ee0], eax
e28c6: mov      ebx, 0x1843cc
e28cb: mov      eax, dword ptr [esi]
e28cd: add      eax, dword ptr [0x265ed8]
e28d3: imul     dword ptr [ebx]
e28d5: mov      ecx, eax
e28d7: mov      ebp, edx
e28d9: mov      eax, dword ptr [esi + 4]
e28dc: add      eax, dword ptr [0x265edc]
e28e2: imul     dword ptr [ebx + 0xc]
e28e5: add      ecx, eax
e28e7: adc      ebp, edx
e28e9: mov      eax, dword ptr [esi + 8]
e28ec: add      eax, dword ptr [0x265ee0]
e28f2: imul     dword ptr [ebx + 0x18]
e28f5: add      eax, ecx
e28f7: adc      edx, ebp
e28f9: shrd     eax, edx, 0xe
e28fd: stosd    dword ptr es:[edi], eax
e28fe: mov      eax, dword ptr [esi]
e2900: add      eax, dword ptr [0x265ed8]
e2906: imul     dword ptr [ebx + 4]
e2909: mov      ecx, eax
e290b: mov      ebp, edx
e290d: mov      eax, dword ptr [esi + 4]
e2910: add      eax, dword ptr [0x265edc]
e2916: imul     dword ptr [ebx + 0x10]
e2919: add      ecx, eax
e291b: adc      ebp, edx
e291d: mov      eax, dword ptr [esi + 8]
e2920: add      eax, dword ptr [0x265ee0]
e2926: imul     dword ptr [ebx + 0x1c]
e2929: add      eax, ecx
e292b: adc      edx, ebp
e292d: shrd     eax, edx, 0xe
e2931: stosd    dword ptr es:[edi], eax
e2932: mov      eax, dword ptr [esi]
e2934: add      eax, dword ptr [0x265ed8]
e293a: imul     dword ptr [ebx + 8]
e293d: mov      ecx, eax
e293f: mov      ebp, edx
e2941: mov      eax, dword ptr [esi + 4]
e2944: add      eax, dword ptr [0x265edc]
e294a: imul     dword ptr [ebx + 0x14]
e294d: add      ecx, eax
e294f: adc      ebp, edx
e2951: mov      eax, dword ptr [esi + 8]
e2954: add      eax, dword ptr [0x265ee0]
e295a: imul     dword ptr [ebx + 0x20]
e295d: add      eax, ecx
e295f: adc      edx, ebp
e2961: shrd     eax, edx, 0xe
e2965: stosd    dword ptr es:[edi], eax
e2966: add      edi, 4
e2969: add      esi, 0xc
e296c: cmp      dword ptr [0x265efc], edi
e2972: jne      0xe28cb
e2978: ret      
e2979: and      eax, 0xfff
e297e: movsx    ebx, word ptr [eax + eax + 0x2703a0]
e2986: movsx    eax, word ptr [eax + eax + 0x26fba0]
e298e: sub      ecx, ecx
e2990: neg      eax
e2992: mov      dword ptr [edi], ebx
e2994: mov      dword ptr [edi + 4], eax
e2997: mov      dword ptr [edi + 8], ecx
e299a: neg      eax
e299c: mov      dword ptr [edi + 0xc], eax
e299f: mov      dword ptr [edi + 0x10], ebx
e29a2: mov      dword ptr [edi + 0x14], ecx
e29a5: mov      dword ptr [edi + 0x18], ecx
e29a8: mov      dword ptr [edi + 0x1c], ecx
e29ab: mov      dword ptr [edi + 0x20], 0x3fff
e29b2: ret      
e29b3: push     ebp
e29b4: and      ebx, 0xfff
e29ba: and      ecx, 0xfff
e29c0: and      edx, 0xfff
e29c6: movsx    eax, word ptr [ebx + ebx + 0x26fba0]
e29ce: mov      dword ptr [0x265ee4], eax
e29d3: movsx    eax, word ptr [ebx + ebx + 0x2703a0]
e29db: mov      dword ptr [0x265ef0], eax
e29e0: movsx    eax, word ptr [ecx + ecx + 0x26fba0]
e29e8: mov      dword ptr [0x265ee8], eax
e29ed: movsx    eax, word ptr [ecx + ecx + 0x2703a0]
e29f5: mov      dword ptr [0x265ef4], eax
e29fa: movsx    eax, word ptr [edx + edx + 0x26fba0]
e2a02: mov      dword ptr [0x265eec], eax
e2a07: movsx    eax, word ptr [edx + edx + 0x2703a0]
e2a0f: mov      dword ptr [0x265ef8], eax
e2a14: mov      eax, dword ptr [0x265ee4]
e2a19: imul     dword ptr [0x265ee8]
e2a1f: shrd     eax, edx, 0xe
e2a23: imul     dword ptr [0x265eec]
e2a29: shrd     eax, edx, 0xe
e2a2d: mov      ebx, eax
e2a2f: mov      eax, dword ptr [0x265ef4]
e2a34: imul     dword ptr [0x265ef8]
e2a3a: shrd     eax, edx, 0xe
e2a3e: sub      eax, ebx
e2a40: stosd    dword ptr es:[edi], eax
e2a41: mov      eax, dword ptr [0x265ee4]
e2a46: imul     dword ptr [0x265ee8]
e2a4c: shrd     eax, edx, 0xe
e2a50: imul     dword ptr [0x265ef8]
e2a56: shrd     eax, edx, 0xe
e2a5a: mov      ebx, eax
e2a5c: mov      eax, dword ptr [0x265ef4]
e2a61: imul     dword ptr [0x265eec]
e2a67: shrd     eax, edx, 0xe
e2a6b: add      eax, ebx
e2a6d: neg      eax
e2a6f: stosd    dword ptr es:[edi], eax
e2a70: mov      eax, dword ptr [0x265ef0]
e2a75: imul     dword ptr [0x265ee8]
e2a7b: shrd     eax, edx, 0xe
e2a7f: neg      eax
e2a81: stosd    dword ptr es:[edi], eax
e2a82: mov      eax, dword ptr [0x265ef0]
e2a87: imul     dword ptr [0x265eec]
e2a8d: shrd     eax, edx, 0xe
e2a91: stosd    dword ptr es:[edi], eax
e2a92: mov      eax, dword ptr [0x265ef0]
e2a97: imul     dword ptr [0x265ef8]
e2a9d: shrd     eax, edx, 0xe
e2aa1: stosd    dword ptr es:[edi], eax
e2aa2: mov      eax, dword ptr [0x265ee4]
e2aa7: neg      eax
e2aa9: stosd    dword ptr es:[edi], eax
e2aaa: mov      eax, dword ptr [0x265ee4]
e2aaf: imul     dword ptr [0x265ef4]
e2ab5: shrd     eax, edx, 0xe
e2ab9: imul     dword ptr [0x265eec]
e2abf: shrd     eax, edx, 0xe
e2ac3: mov      ebx, eax
e2ac5: mov      eax, dword ptr [0x265ee8]
e2aca: imul     dword ptr [0x265ef8]
e2ad0: shrd     eax, edx, 0xe
e2ad4: add      eax, ebx
e2ad6: stosd    dword ptr es:[edi], eax
e2ad7: mov      eax, dword ptr [0x265ee8]
e2adc: imul     dword ptr [0x265eec]
e2ae2: shrd     eax, edx, 0xe
e2ae6: mov      ebx, eax
e2ae8: mov      eax, dword ptr [0x265ee4]
e2aed: imul     dword ptr [0x265ef4]
e2af3: shrd     eax, edx, 0xe
e2af7: imul     dword ptr [0x265ef8]
e2afd: shrd     eax, edx, 0xe
e2b01: sub      eax, ebx
e2b03: stosd    dword ptr es:[edi], eax
e2b04: mov      eax, dword ptr [0x265ef0]
e2b09: imul     dword ptr [0x265ef4]
e2b0f: shrd     eax, edx, 0xe
e2b13: stosd    dword ptr es:[edi], eax
e2b14: pop      ebp
e2b15: ret      
e2b16: push     ebp
e2b17: neg      ebx
e2b19: neg      ecx
e2b1b: neg      edx
e2b1d: and      ebx, 0xfff
e2b23: and      ecx, 0xfff
e2b29: and      edx, 0xfff
e2b2f: movsx    eax, word ptr [ebx + ebx + 0x26fba0]
e2b37: mov      dword ptr [0x265ee4], eax
e2b3c: movsx    eax, word ptr [ebx + ebx + 0x2703a0]
e2b44: mov      dword ptr [0x265ef0], eax
e2b49: movsx    eax, word ptr [ecx + ecx + 0x26fba0]
e2b51: mov      dword ptr [0x265ee8], eax
e2b56: movsx    eax, word ptr [ecx + ecx + 0x2703a0]
e2b5e: mov      dword ptr [0x265ef4], eax
e2b63: movsx    eax, word ptr [edx + edx + 0x26fba0]
e2b6b: mov      dword ptr [0x265eec], eax
e2b70: movsx    eax, word ptr [edx + edx + 0x2703a0]
e2b78: mov      dword ptr [0x265ef8], eax
e2b7d: mov      eax, dword ptr [0x265ee4]
e2b82: imul     dword ptr [0x265ee8]
e2b88: shrd     eax, edx, 0xe
e2b8c: imul     dword ptr [0x265eec]
e2b92: shrd     eax, edx, 0xe
e2b96: mov      ebx, eax
e2b98: mov      eax, dword ptr [0x265ef4]
e2b9d: imul     dword ptr [0x265ef8]
e2ba3: shrd     eax, edx, 0xe
e2ba7: sub      eax, ebx
e2ba9: stosd    dword ptr es:[edi], eax
e2baa: mov      eax, dword ptr [0x265ef0]
e2baf: imul     dword ptr [0x265eec]
e2bb5: shrd     eax, edx, 0xe
e2bb9: stosd    dword ptr es:[edi], eax
e2bba: mov      eax, dword ptr [0x265ee4]
e2bbf: imul     dword ptr [0x265ef4]
e2bc5: shrd     eax, edx, 0xe
e2bc9: imul     dword ptr [0x265eec]
e2bcf: shrd     eax, edx, 0xe
e2bd3: mov      ebx, eax
e2bd5: mov      eax, dword ptr [0x265ee8]
e2bda: imul     dword ptr [0x265ef8]
e2be0: shrd     eax, edx, 0xe
e2be4: add      eax, ebx
e2be6: stosd    dword ptr es:[edi], eax
e2be7: mov      eax, dword ptr [0x265ee4]
e2bec: imul     dword ptr [0x265ee8]
e2bf2: shrd     eax, edx, 0xe
e2bf6: imul     dword ptr [0x265ef8]
e2bfc: shrd     eax, edx, 0xe
e2c00: mov      ebx, eax
e2c02: mov      eax, dword ptr [0x265ef4]
e2c07: imul     dword ptr [0x265eec]
e2c0d: shrd     eax, edx, 0xe
e2c11: add      eax, ebx
e2c13: neg      eax
e2c15: stosd    dword ptr es:[edi], eax
e2c16: mov      eax, dword ptr [0x265ef0]
e2c1b: imul     dword ptr [0x265ef8]
e2c21: shrd     eax, edx, 0xe
e2c25: stosd    dword ptr es:[edi], eax
e2c26: mov      eax, dword ptr [0x265ee8]
e2c2b: imul     dword ptr [0x265eec]
e2c31: shrd     eax, edx, 0xe
e2c35: mov      ebx, eax
e2c37: mov      eax, dword ptr [0x265ee4]
e2c3c: imul     dword ptr [0x265ef4]
e2c42: shrd     eax, edx, 0xe
e2c46: imul     dword ptr [0x265ef8]
e2c4c: shrd     eax, edx, 0xe
e2c50: sub      eax, ebx
e2c52: stosd    dword ptr es:[edi], eax
e2c53: mov      eax, dword ptr [0x265ef0]
e2c58: imul     dword ptr [0x265ee8]
e2c5e: shrd     eax, edx, 0xe
e2c62: neg      eax
e2c64: stosd    dword ptr es:[edi], eax
e2c65: mov      eax, dword ptr [0x265ee4]
e2c6a: neg      eax
e2c6c: stosd    dword ptr es:[edi], eax
e2c6d: mov      eax, dword ptr [0x265ef0]
e2c72: imul     dword ptr [0x265ef4]
e2c78: shrd     eax, edx, 0xe
e2c7c: stosd    dword ptr es:[edi], eax
e2c7d: pop      ebp
e2c7e: ret      
e2c7f: push     ebp
e2c80: mov      eax, dword ptr [esi]
e2c82: imul     dword ptr [ebx]
e2c84: mov      ecx, eax
e2c86: mov      ebp, edx
e2c88: mov      eax, dword ptr [esi + 4]
e2c8b: imul     dword ptr [ebx + 0xc]
e2c8e: add      ecx, eax
e2c90: adc      ebp, edx
e2c92: mov      eax, dword ptr [esi + 8]
e2c95: imul     dword ptr [ebx + 0x18]
e2c98: add      eax, ecx
e2c9a: adc      edx, ebp
e2c9c: shrd     eax, edx, 0xe
e2ca0: stosd    dword ptr es:[edi], eax
e2ca1: mov      eax, dword ptr [esi]
e2ca3: imul     dword ptr [ebx + 4]
e2ca6: mov      ecx, eax
e2ca8: mov      ebp, edx
e2caa: mov      eax, dword ptr [esi + 4]
e2cad: imul     dword ptr [ebx + 0x10]
e2cb0: add      ecx, eax
e2cb2: adc      ebp, edx
e2cb4: mov      eax, dword ptr [esi + 8]
e2cb7: imul     dword ptr [ebx + 0x1c]
e2cba: add      eax, ecx
e2cbc: adc      edx, ebp
e2cbe: shrd     eax, edx, 0xe
e2cc2: stosd    dword ptr es:[edi], eax
e2cc3: mov      eax, dword ptr [esi]
e2cc5: imul     dword ptr [ebx + 8]
e2cc8: mov      ecx, eax
e2cca: mov      ebp, edx
e2ccc: mov      eax, dword ptr [esi + 4]
e2ccf: imul     dword ptr [ebx + 0x14]
e2cd2: add      ecx, eax
e2cd4: adc      ebp, edx
e2cd6: mov      eax, dword ptr [esi + 8]
e2cd9: imul     dword ptr [ebx + 0x20]
e2cdc: add      eax, ecx
e2cde: adc      edx, ebp
e2ce0: shrd     eax, edx, 0xe
e2ce4: stosd    dword ptr es:[edi], eax
e2ce5: mov      eax, dword ptr [esi + 0xc]
e2ce8: imul     dword ptr [ebx]
e2cea: mov      ecx, eax
e2cec: mov      ebp, edx
e2cee: mov      eax, dword ptr [esi + 0x10]
e2cf1: imul     dword ptr [ebx + 0xc]
e2cf4: add      ecx, eax
e2cf6: adc      ebp, edx
e2cf8: mov      eax, dword ptr [esi + 0x14]
e2cfb: imul     dword ptr [ebx + 0x18]
e2cfe: add      eax, ecx
e2d00: adc      edx, ebp
e2d02: shrd     eax, edx, 0xe
e2d06: stosd    dword ptr es:[edi], eax
e2d07: mov      eax, dword ptr [esi + 0xc]
e2d0a: imul     dword ptr [ebx + 4]
e2d0d: mov      ecx, eax
e2d0f: mov      ebp, edx
e2d11: mov      eax, dword ptr [esi + 0x10]
e2d14: imul     dword ptr [ebx + 0x10]
e2d17: add      ecx, eax
e2d19: adc      ebp, edx
e2d1b: mov      eax, dword ptr [esi + 0x14]
e2d1e: imul     dword ptr [ebx + 0x1c]
e2d21: add      eax, ecx
e2d23: adc      edx, ebp
e2d25: shrd     eax, edx, 0xe
e2d29: stosd    dword ptr es:[edi], eax
e2d2a: mov      eax, dword ptr [esi + 0xc]
e2d2d: imul     dword ptr [ebx + 8]
e2d30: mov      ecx, eax
e2d32: mov      ebp, edx
e2d34: mov      eax, dword ptr [esi + 0x10]
e2d37: imul     dword ptr [ebx + 0x14]
e2d3a: add      ecx, eax
e2d3c: adc      ebp, edx
e2d3e: mov      eax, dword ptr [esi + 0x14]
e2d41: imul     dword ptr [ebx + 0x20]
e2d44: add      eax, ecx
e2d46: adc      edx, ebp
e2d48: shrd     eax, edx, 0xe
e2d4c: stosd    dword ptr es:[edi], eax
e2d4d: mov      eax, dword ptr [esi + 0x18]
e2d50: imul     dword ptr [ebx]
e2d52: mov      ecx, eax
e2d54: mov      ebp, edx
e2d56: mov      eax, dword ptr [esi + 0x1c]
e2d59: imul     dword ptr [ebx + 0xc]
e2d5c: add      ecx, eax
e2d5e: adc      ebp, edx
e2d60: mov      eax, dword ptr [esi + 0x20]
e2d63: imul     dword ptr [ebx + 0x18]
e2d66: add      eax, ecx
e2d68: adc      edx, ebp
e2d6a: shrd     eax, edx, 0xe
e2d6e: stosd    dword ptr es:[edi], eax
e2d6f: mov      eax, dword ptr [esi + 0x18]
e2d72: imul     dword ptr [ebx + 4]
e2d75: mov      ecx, eax
e2d77: mov      ebp, edx
e2d79: mov      eax, dword ptr [esi + 0x1c]
e2d7c: imul     dword ptr [ebx + 0x10]
e2d7f: add      ecx, eax
e2d81: adc      ebp, edx
e2d83: mov      eax, dword ptr [esi + 0x20]
e2d86: imul     dword ptr [ebx + 0x1c]
e2d89: add      eax, ecx
e2d8b: adc      edx, ebp
e2d8d: shrd     eax, edx, 0xe
e2d91: stosd    dword ptr es:[edi], eax
e2d92: mov      eax, dword ptr [esi + 0x18]
e2d95: imul     dword ptr [ebx + 8]
e2d98: mov      ecx, eax
e2d9a: mov      ebp, edx
e2d9c: mov      eax, dword ptr [esi + 0x1c]
e2d9f: imul     dword ptr [ebx + 0x14]
e2da2: add      ecx, eax
e2da4: adc      ebp, edx
e2da6: mov      eax, dword ptr [esi + 0x20]
e2da9: imul     dword ptr [ebx + 0x20]
e2dac: add      eax, ecx
e2dae: adc      edx, ebp
e2db0: shrd     eax, edx, 0xe
e2db4: stosd    dword ptr es:[edi], eax
e2db5: pop      ebp
e2db6: ret      
e2db7: int3     
e2db8: sub      edx, edx
e2dba: and      eax, 0xfff
e2dbf: movsx    edx, word ptr [eax + eax + 0x26fba0]
e2dc7: mov      dword ptr [0x265ee4], edx
e2dcd: movsx    eax, word ptr [eax + eax + 0x2703a0]
e2dd5: mov      dword ptr [0x265ef0], eax
e2dda: mov      eax, dword ptr [ebx]
e2ddc: stosd    dword ptr es:[edi], eax
e2ddd: mov      eax, dword ptr [0x265ef0]
e2de2: imul     dword ptr [ebx + 4]
e2de5: mov      ecx, eax
e2de7: mov      esi, edx
e2de9: mov      eax, dword ptr [0x265ee4]
e2dee: imul     dword ptr [ebx + 8]
e2df1: add      eax, ecx
e2df3: adc      edx, esi
e2df5: shrd     eax, edx, 0xe
e2df9: stosd    dword ptr es:[edi], eax
e2dfa: mov      eax, dword ptr [0x265ee4]
e2dff: imul     dword ptr [ebx + 4]
e2e02: mov      ecx, eax
e2e04: mov      esi, edx
e2e06: mov      eax, dword ptr [0x265ef0]
e2e0b: imul     dword ptr [ebx + 8]
e2e0e: sub      eax, ecx
e2e10: sbb      edx, esi
e2e12: shrd     eax, edx, 0xe
e2e16: stosd    dword ptr es:[edi], eax
e2e17: mov      eax, dword ptr [ebx + 0xc]
e2e1a: stosd    dword ptr es:[edi], eax
e2e1b: mov      eax, dword ptr [0x265ef0]
e2e20: imul     dword ptr [ebx + 0x10]
e2e23: mov      ecx, eax
e2e25: mov      esi, edx
e2e27: mov      eax, dword ptr [0x265ee4]
e2e2c: imul     dword ptr [ebx + 0x14]
e2e2f: add      eax, ecx
e2e31: adc      edx, esi
e2e33: shrd     eax, edx, 0xe
e2e37: stosd    dword ptr es:[edi], eax
e2e38: mov      eax, dword ptr [0x265ee4]
e2e3d: imul     dword ptr [ebx + 0x10]
e2e40: mov      ecx, eax
e2e42: mov      esi, edx
e2e44: mov      eax, dword ptr [0x265ef0]
e2e49: imul     dword ptr [ebx + 0x14]
e2e4c: sub      eax, ecx
e2e4e: sbb      edx, esi
e2e50: shrd     eax, edx, 0xe
e2e54: stosd    dword ptr es:[edi], eax
e2e55: mov      eax, dword ptr [ebx + 0x18]
e2e58: stosd    dword ptr es:[edi], eax
e2e59: mov      eax, dword ptr [0x265ef0]
e2e5e: imul     dword ptr [ebx + 0x1c]
e2e61: mov      ecx, eax
e2e63: mov      esi, edx
e2e65: mov      eax, dword ptr [0x265ee4]
e2e6a: imul     dword ptr [ebx + 0x20]
e2e6d: add      eax, ecx
e2e6f: adc      edx, esi
e2e71: shrd     eax, edx, 0xe
e2e75: stosd    dword ptr es:[edi], eax
e2e76: mov      eax, dword ptr [0x265ee4]
e2e7b: imul     dword ptr [ebx + 0x1c]
e2e7e: mov      ecx, eax
e2e80: mov      esi, edx
e2e82: mov      eax, dword ptr [0x265ef0]
e2e87: imul     dword ptr [ebx + 0x20]
e2e8a: sub      eax, ecx
e2e8c: sbb      edx, esi
e2e8e: shrd     eax, edx, 0xe
e2e92: stosd    dword ptr es:[edi], eax
e2e93: ret      
e2e94: sub      edx, edx
e2e96: and      eax, 0xfff
e2e9b: movsx    edx, word ptr [eax + eax + 0x26fba0]
e2ea3: mov      dword ptr [0x265ee8], edx
e2ea9: movsx    eax, word ptr [eax + eax + 0x2703a0]
e2eb1: mov      dword ptr [0x265ef4], eax
e2eb6: mov      eax, dword ptr [0x265ef4]
e2ebb: imul     dword ptr [ebx]
e2ebd: mov      ecx, eax
e2ebf: mov      esi, edx
e2ec1: mov      eax, dword ptr [0x265ee8]
e2ec6: imul     dword ptr [ebx + 8]
e2ec9: add      eax, ecx
e2ecb: adc      edx, esi
e2ecd: shrd     eax, edx, 0xe
e2ed1: stosd    dword ptr es:[edi], eax
e2ed2: mov      eax, dword ptr [ebx + 4]
e2ed5: stosd    dword ptr es:[edi], eax
e2ed6: mov      eax, dword ptr [0x265ee8]
e2edb: imul     dword ptr [ebx]
e2edd: mov      ecx, eax
e2edf: mov      esi, edx
e2ee1: mov      eax, dword ptr [0x265ef4]
e2ee6: imul     dword ptr [ebx + 8]
e2ee9: sub      eax, ecx
e2eeb: sbb      edx, esi
e2eed: shrd     eax, edx, 0xe
e2ef1: stosd    dword ptr es:[edi], eax
e2ef2: mov      eax, dword ptr [0x265ef4]
e2ef7: imul     dword ptr [ebx + 0xc]
e2efa: mov      ecx, eax
e2efc: mov      esi, edx
e2efe: mov      eax, dword ptr [0x265ee8]
e2f03: imul     dword ptr [ebx + 0x14]
e2f06: add      eax, ecx
e2f08: adc      edx, esi
e2f0a: shrd     eax, edx, 0xe
e2f0e: stosd    dword ptr es:[edi], eax
e2f0f: mov      eax, dword ptr [ebx + 0x10]
e2f12: stosd    dword ptr es:[edi], eax
e2f13: mov      eax, dword ptr [0x265ee8]
e2f18: imul     dword ptr [ebx + 0xc]
e2f1b: mov      ecx, eax
e2f1d: mov      esi, edx
e2f1f: mov      eax, dword ptr [0x265ef4]
e2f24: imul     dword ptr [ebx + 0x14]
e2f27: sub      eax, ecx
e2f29: sbb      edx, esi
e2f2b: shrd     eax, edx, 0xe
e2f2f: stosd    dword ptr es:[edi], eax
e2f30: mov      eax, dword ptr [0x265ef4]
e2f35: imul     dword ptr [ebx + 0x18]
e2f38: mov      ecx, eax
e2f3a: mov      esi, edx
e2f3c: mov      eax, dword ptr [0x265ee8]
e2f41: imul     dword ptr [ebx + 0x20]
e2f44: add      eax, ecx
e2f46: adc      edx, esi
e2f48: shrd     eax, edx, 0xe
e2f4c: stosd    dword ptr es:[edi], eax
e2f4d: mov      eax, dword ptr [ebx + 0x1c]
e2f50: stosd    dword ptr es:[edi], eax
e2f51: mov      eax, dword ptr [0x265ee8]
e2f56: imul     dword ptr [ebx + 0x18]
e2f59: mov      ecx, eax
e2f5b: mov      esi, edx
e2f5d: mov      eax, dword ptr [0x265ef4]
e2f62: imul     dword ptr [ebx + 0x20]
e2f65: sub      eax, ecx
e2f67: sbb      edx, esi
e2f69: shrd     eax, edx, 0xe
e2f6d: stosd    dword ptr es:[edi], eax
e2f6e: ret      
e2f6f: sub      edx, edx
e2f71: and      eax, 0xfff
e2f76: movsx    edx, word ptr [eax + eax + 0x26fba0]
e2f7e: mov      dword ptr [0x265eec], edx
e2f84: movsx    eax, word ptr [eax + eax + 0x2703a0]
e2f8c: mov      dword ptr [0x265ef8], eax
e2f91: mov      eax, dword ptr [0x265eec]
e2f96: imul     dword ptr [ebx + 0xc]
e2f99: mov      ecx, eax
e2f9b: mov      esi, edx
e2f9d: mov      eax, dword ptr [0x265ef8]
e2fa2: imul     dword ptr [ebx]
e2fa4: sub      eax, ecx
e2fa6: sbb      edx, esi
e2fa8: shrd     eax, edx, 0xe
e2fac: stosd    dword ptr es:[edi], eax
e2fad: mov      eax, dword ptr [0x265eec]
e2fb2: imul     dword ptr [ebx + 0x10]
e2fb5: mov      ecx, eax
e2fb7: mov      esi, edx
e2fb9: mov      eax, dword ptr [0x265ef8]
e2fbe: imul     dword ptr [ebx + 4]
e2fc1: sub      eax, ecx
e2fc3: sbb      edx, esi
e2fc5: shrd     eax, edx, 0xe
e2fc9: stosd    dword ptr es:[edi], eax
e2fca: mov      eax, dword ptr [0x265eec]
e2fcf: imul     dword ptr [ebx + 0x14]
e2fd2: mov      ecx, eax
e2fd4: mov      esi, edx
e2fd6: mov      eax, dword ptr [0x265ef8]
e2fdb: imul     dword ptr [ebx + 8]
e2fde: sub      eax, ecx
e2fe0: sbb      edx, esi
e2fe2: shrd     eax, edx, 0xe
e2fe6: stosd    dword ptr es:[edi], eax
e2fe7: mov      eax, dword ptr [0x265eec]
e2fec: imul     dword ptr [ebx]
e2fee: mov      ecx, eax
e2ff0: mov      esi, edx
e2ff2: mov      eax, dword ptr [0x265ef8]
e2ff7: imul     dword ptr [ebx + 0xc]
e2ffa: add      eax, ecx
e2ffc: adc      edx, esi
e2ffe: shrd     eax, edx, 0xe
e3002: stosd    dword ptr es:[edi], eax
e3003: mov      eax, dword ptr [0x265eec]
e3008: imul     dword ptr [ebx + 4]
e300b: mov      ecx, eax
e300d: mov      esi, edx
e300f: mov      eax, dword ptr [0x265ef8]
e3014: imul     dword ptr [ebx + 0x10]
e3017: add      eax, ecx
e3019: adc      edx, esi
e301b: shrd     eax, edx, 0xe
e301f: stosd    dword ptr es:[edi], eax
e3020: mov      eax, dword ptr [0x265eec]
e3025: imul     dword ptr [ebx + 8]
e3028: mov      ecx, eax
e302a: mov      esi, edx
e302c: mov      eax, dword ptr [0x265ef8]
e3031: imul     dword ptr [ebx + 0x14]
e3034: add      eax, ecx
e3036: adc      edx, esi
e3038: shrd     eax, edx, 0xe
e303c: stosd    dword ptr es:[edi], eax
e303d: lea      esi, [ebx + 0x18]
e3040: movsd    dword ptr es:[edi], dword ptr [esi]
e3041: movsd    dword ptr es:[edi], dword ptr [esi]
e3042: movsd    dword ptr es:[edi], dword ptr [esi]
e3043: ret      
e3044: push     ebp
e3045: call     0xe309d
e304a: mov      dword ptr [edi + 4], eax
e304d: mov      dword ptr [edi + 0x10], ebx
e3050: mov      dword ptr [edi + 0x1c], ecx
e3053: sub      ecx, ecx
e3055: call     0xe309d
e305a: neg      eax
e305c: mov      dword ptr [edi], ebx
e305e: mov      dword ptr [edi + 0xc], eax
e3061: mov      dword ptr [edi + 0x18], ecx
e3064: mov      eax, dword ptr [edi + 0xc]
e3067: imul     dword ptr [edi + 0x1c]
e306a: shrd     eax, edx, 0xe
e306e: mov      dword ptr [edi + 8], eax
e3071: mov      eax, dword ptr [edi]
e3073: neg      eax
e3075: imul     dword ptr [edi + 0x1c]
e3078: shrd     eax, edx, 0xe
e307c: mov      dword ptr [edi + 0x14], eax
e307f: mov      eax, dword ptr [edi]
e3081: imul     dword ptr [edi + 0x10]
e3084: mov      ebx, eax
e3086: mov      ecx, edx
e3088: mov      eax, dword ptr [edi + 0xc]
e308b: neg      eax
e308d: imul     dword ptr [edi + 4]
e3090: add      eax, ebx
e3092: adc      edx, ecx
e3094: shrd     eax, edx, 0xe
e3098: mov      dword ptr [edi + 0x20], eax
e309b: pop      ebp
e309c: ret      
e309d: push     eax
e309e: push     ebx
e309f: push     ecx
e30a0: imul     eax
e30a2: mov      ebp, eax
e30a4: mov      esi, edx
e30a6: mov      eax, ebx
e30a8: imul     eax
e30aa: add      ebp, eax
e30ac: adc      esi, edx
e30ae: mov      eax, ecx
e30b0: imul     eax
e30b2: add      eax, ebp
e30b4: adc      edx, esi
e30b6: sub      ecx, ecx
e30b8: test     edx, edx
e30ba: jne      0xe30c3
e30bc: cmp      eax, 0x3fffffff
e30c1: jb       0xe30cd
e30c3: shrd     eax, edx, 2
e30c7: shr      edx, 2
e30ca: inc      ecx
e30cb: jmp      0xe30b8
e30cd: call     0xe313c
e30d2: shl      eax, cl
e30d4: mov      esi, eax
e30d6: test     esi, esi
e30d8: jne      0xe30df
e30da: mov      esi, 1
e30df: pop      eax
e30e0: mov      edx, eax
e30e2: shl      eax, 0xe
e30e5: sar      edx, 0x12
e30e8: idiv     esi
e30ea: mov      ecx, eax
e30ec: pop      eax
e30ed: mov      edx, eax
e30ef: shl      eax, 0xe
e30f2: sar      edx, 0x12
e30f5: idiv     esi
e30f7: mov      ebx, eax
e30f9: pop      eax
e30fa: mov      edx, eax
e30fc: shl      eax, 0xe
e30ff: sar      edx, 0x12
e3102: idiv     esi
e3104: ret      
e3105: push     ebp
e3106: imul     eax
e3108: mov      ebp, eax
e310a: mov      esi, edx
e310c: mov      eax, ebx
e310e: imul     eax
e3110: add      ebp, eax
e3112: adc      esi, edx
e3114: mov      eax, ecx
e3116: imul     eax
e3118: add      eax, ebp
e311a: adc      edx, esi
e311c: sub      ecx, ecx
e311e: test     edx, edx
e3120: jne      0xe3129
e3122: cmp      eax, 0x3fffffff
e3127: jb       0xe3133
e3129: shrd     eax, edx, 2
e312d: shr      edx, 2
e3130: inc      ecx
e3131: jmp      0xe311e
e3133: call     0xe313c
e3138: shl      eax, cl
e313a: pop      ebp
e313b: ret      
e313c: push     ebx
e313d: push     ecx
e313e: push     edx
e313f: sub      ecx, ecx
e3141: mov      ebx, 0x10000000
e3146: mov      edx, ecx
e3148: add      edx, ebx
e314a: sar      ecx, 1
e314c: cmp      eax, edx
e314e: jl       0xe3154
e3150: sub      eax, edx
e3152: add      ecx, ebx
e3154: sar      ebx, 2
e3157: jne      0xe3146
e3159: mov      eax, ecx
e315b: pop      edx
e315c: pop      ecx
e315d: pop      ebx
e315e: ret      
e315f: push     ebp
e3160: mov      esi, eax
e3162: mov      ebp, ebx
e3164: test     eax, eax
e3166: jg       0xe316a
e3168: neg      eax
e316a: test     ebx, ebx
e316c: jg       0xe3170
e316e: neg      ebx
e3170: cmp      ebx, eax
e3172: setle    cl
e3175: jg       0xe3178
e3177: xchg     ebx, eax
e3178: test     ebx, ebx
e317a: je       0xe31ab
e317c: mov      edx, eax
e317e: shl      eax, 0xe
e3181: sar      edx, 0x12
e3184: idiv     ebx
e3186: sar      eax, 4
e3189: mov      ax, word ptr [eax + eax + 0x2723a0]
e3191: test     cl, cl
e3193: je       0xe319c
e3195: neg      eax
e3197: add      eax, 0x400
e319c: xor      esi, ebp
e319e: jge      0xe31a2
e31a0: neg      eax
e31a2: test     ebp, ebp
e31a4: jge      0xe31ab
e31a6: add      eax, 0x800
e31ab: and      eax, 0xfff
e31b0: pop      ebp
e31b1: ret      
e31b2: mov      eax, dword ptr [esi]
e31b4: mov      dword ptr [0x265f00], eax
e31b9: mov      eax, dword ptr [esi + 4]
e31bc: mov      dword ptr [0x265f04], eax
e31c1: mov      eax, dword ptr [esi + 8]
e31c4: mov      dword ptr [0x265f08], eax
e31c9: mov      eax, dword ptr [esi + 0xc]
e31cc: mov      dword ptr [0x265f0c], eax
e31d1: mov      eax, dword ptr [esi + 0x10]
e31d4: mov      dword ptr [0x265f10], eax
e31d9: mov      eax, dword ptr [esi + 0x14]
e31dc: mov      dword ptr [0x265f14], eax
e31e1: mov      eax, dword ptr [0x265f00]
e31e6: imul     eax
e31e8: mov      ebx, eax
e31ea: mov      ecx, edx
e31ec: mov      eax, dword ptr [0x265f04]
e31f1: imul     eax
e31f3: add      ebx, eax
e31f5: adc      ecx, edx
e31f7: mov      eax, dword ptr [0x265f08]
e31fc: imul     eax
e31fe: add      eax, ebx
e3200: adc      edx, ecx
e3202: shl      edx, 0x10
e3205: mov      edx, eax
e3207: mov      eax, edx
e3209: call     0xe313c
e320e: mov      ebx, eax
e3210: mov      eax, dword ptr [0x265f00]
e3215: cwd      
e3217: shld     edx, eax, 0xe
e321b: shl      eax, 0xe
e321e: idiv     ebx
e3220: mov      dword ptr [0x265f00], eax
e3225: mov      eax, dword ptr [0x265f04]
e322a: cwd      
e322c: shld     edx, eax, 0xe
e3230: shl      eax, 0xe
e3233: idiv     ebx
e3235: mov      dword ptr [0x265f04], eax
e323a: mov      eax, dword ptr [0x265f08]
e323f: cwd      
e3241: shld     edx, eax, 0xe
e3245: shl      eax, 0xe
e3248: idiv     ebx
e324a: mov      dword ptr [0x265f08], eax
e324f: mov      eax, dword ptr [0x265f0c]
e3254: imul     eax
e3256: mov      ebx, eax
e3258: mov      ecx, edx
e325a: mov      eax, dword ptr [0x265f10]
e325f: imul     eax
e3261: add      ebx, eax
e3263: adc      ecx, edx
e3265: mov      eax, dword ptr [0x265f14]
e326a: imul     eax
e326c: add      eax, ebx
e326e: adc      edx, ecx
e3270: shl      edx, 0x10
e3273: mov      edx, eax
e3275: mov      eax, edx
e3277: call     0xe313c
e327c: mov      ebx, eax
e327e: mov      eax, dword ptr [0x265f0c]
e3283: cwd      
e3285: shld     edx, eax, 0xe
e3289: shl      eax, 0xe
e328c: idiv     ebx
e328e: mov      dword ptr [0x265f0c], eax
e3293: mov      eax, dword ptr [0x265f10]
e3298: cwd      
e329a: shld     edx, eax, 0xe
e329e: shl      eax, 0xe
e32a1: idiv     ebx
e32a3: mov      dword ptr [0x265f10], eax
e32a8: mov      eax, dword ptr [0x265f14]
e32ad: cwd      
e32af: shld     edx, eax, 0xe
e32b3: shl      eax, 0xe
e32b6: idiv     ebx
e32b8: mov      dword ptr [0x265f14], eax
e32bd: mov      eax, dword ptr [0x265f08]
e32c2: imul     dword ptr [0x265f10]
e32c8: mov      ebx, eax
e32ca: mov      ecx, edx
e32cc: mov      eax, dword ptr [0x265f04]
e32d1: imul     dword ptr [0x265f14]
e32d7: sub      eax, ebx
e32d9: sbb      edx, ecx
e32db: shrd     eax, edx, 0xe
e32df: mov      dword ptr [0x265f18], eax
e32e4: mov      eax, dword ptr [0x265f00]
e32e9: imul     dword ptr [0x265f14]
e32ef: mov      ebx, eax
e32f1: mov      ecx, edx
e32f3: mov      eax, dword ptr [0x265f08]
e32f8: imul     dword ptr [0x265f0c]
e32fe: sub      eax, ebx
e3300: sbb      edx, ecx
e3302: shrd     eax, edx, 0xe
e3306: mov      dword ptr [0x265f1c], eax
e330b: mov      eax, dword ptr [0x265f04]
e3310: imul     dword ptr [0x265f0c]
e3316: mov      ebx, eax
e3318: mov      ecx, edx
e331a: mov      eax, dword ptr [0x265f00]
e331f: imul     dword ptr [0x265f10]
e3325: sub      eax, ebx
e3327: sbb      edx, ecx
e3329: shrd     eax, edx, 0xe
e332d: mov      dword ptr [0x265f20], eax
e3332: mov      edi, esi
e3334: mov      eax, dword ptr [0x265f00]
e3339: stosd    dword ptr es:[edi], eax
e333a: mov      eax, dword ptr [0x265f0c]
e333f: stosd    dword ptr es:[edi], eax
e3340: mov      eax, dword ptr [0x265f18]
e3345: stosd    dword ptr es:[edi], eax
e3346: mov      eax, dword ptr [0x265f04]
e334b: stosd    dword ptr es:[edi], eax
e334c: mov      eax, dword ptr [0x265f10]
e3351: stosd    dword ptr es:[edi], eax
e3352: mov      eax, dword ptr [0x265f1c]
e3357: stosd    dword ptr es:[edi], eax
e3358: mov      eax, dword ptr [0x265f08]
e335d: stosd    dword ptr es:[edi], eax
e335e: mov      eax, dword ptr [0x265f14]
e3363: stosd    dword ptr es:[edi], eax
e3364: mov      eax, dword ptr [0x265f20]
e3369: stosd    dword ptr es:[edi], eax
e336a: ret      
e336b: fld      dword ptr [0x1843ac]
e3371: fild     dword ptr [eax + 4]
e3374: fmul     st(1)
e3376: fstp     dword ptr [ebx + 4]
e3379: fild     dword ptr [eax + 0x10]
e337c: fmul     st(1)
e337e: fstp     dword ptr [ebx + 0x10]
e3381: fild     dword ptr [eax + 0x1c]
e3384: fmul     st(1)
e3386: fstp     dword ptr [ebx + 0x1c]
e3389: fild     dword ptr [eax]
e338b: fmul     st(1)
e338d: fstp     dword ptr [ebx]
e338f: fild     dword ptr [eax + 0xc]
e3392: fmul     st(1)
e3394: fstp     dword ptr [ebx + 0xc]
e3397: fild     dword ptr [eax + 0x18]
e339a: fmul     st(1)
e339c: fstp     dword ptr [ebx + 0x18]
e339f: fild     dword ptr [eax + 8]
e33a2: fmul     st(1)
e33a4: fstp     dword ptr [ebx + 8]
e33a7: fild     dword ptr [eax + 0x14]
e33aa: fmul     st(1)
e33ac: fstp     dword ptr [ebx + 0x14]
e33af: fild     dword ptr [eax + 0x20]
e33b2: fmul     st(1)
e33b4: fstp     dword ptr [ebx + 0x20]
e33b7: fstp     st(0)
e33b9: ret      
e33ba: and      eax, 0xfff
e33bf: movsx    eax, word ptr [eax + eax + 0x26fba0]
e33c7: ret      
e33c8: push     ebx
e33c9: push     ecx
e33ca: push     edx
e33cb: mov      ebx, eax
e33cd: and      ebx, 0xf
e33d0: shr      eax, 4
e33d3: and      eax, 0xfff
e33d8: mov      cx, word ptr [eax + eax + 0x26fba0]
e33e0: inc      eax
e33e1: and      eax, 0xfff
e33e6: mov      ax, word ptr [eax + eax + 0x26fba0]
e33ee: sub      eax, ecx
e33f0: mov      edx, eax
e33f2: sar      dx, 0xf
e33f6: idiv     bx
e33f9: add      eax, ecx
e33fb: shl      eax, 0x12
e33fe: sar      eax, 0x12
e3401: pop      edx
e3402: pop      ecx
e3403: pop      ebx
e3404: ret      
e3405: and      eax, 0xfff
e340a: movsx    eax, word ptr [eax + eax + 0x2703a0]
e3412: ret      
e3413: push     ebx
e3414: push     ecx
e3415: push     edx
e3416: mov      ebx, eax
e3418: and      ebx, 0xf
e341b: shr      eax, 4
e341e: and      eax, 0xfff
e3423: mov      cx, word ptr [eax + eax + 0x2703a0]
e342b: inc      eax
e342c: and      eax, 0xfff
e3431: mov      ax, word ptr [eax + eax + 0x2703a0]
e3439: sub      eax, ecx
e343b: mov      edx, eax
e343d: sar      dx, 0xf
e3441: idiv     bx
e3444: add      eax, ecx
e3446: shl      eax, 0x12
e3449: sar      eax, 0x12
e344c: pop      edx
e344d: pop      ecx
e344e: pop      ebx
e344f: ret      
e3450: push     ebp
e3451: mov      eax, dword ptr [esi + 0x10]
e3454: mov      dword ptr [0x184588], eax
e3459: mov      eax, dword ptr [esi + 0x14]
e345c: mov      dword ptr [0x18458c], eax
e3461: mov      eax, dword ptr [esi + 0x18]
e3464: mov      dword ptr [0x184590], eax
e3469: mov      dword ptr [0x1845a8], esi
e346f: mov      esi, dword ptr [esi + 8]
e3472: mov      esi, dword ptr [esi*4 + 0x187b6c]
e3479: add      esi, 0x2e
e347c: mov      eax, dword ptr [esi]
e347e: add      esi, eax
e3480: movsx    ebx, word ptr [esi]
e3483: test     ebx, ebx
e3485: jl       0xe349d
e3487: add      esi, 2
e348a: push     esi
e348b: push     edi
e348c: mov      eax, dword ptr [esi]
e348e: add      esi, eax
e3490: call     dword ptr [ebx + 0x1845b0]
e3496: pop      edi
e3497: pop      esi
e3498: add      esi, 4
e349b: jmp      0xe3480
e349d: pop      ebp
e349e: ret      
e349f: mov      eax, dword ptr [eax + 8]
e34a2: mov      eax, dword ptr [eax*4 + 0x187b6c]
e34a9: mov      eax, dword ptr [eax + 0x22]
e34ac: ret      
e34ad: mov      eax, dword ptr [eax*4 + 0x187b6c]
e34b4: mov      eax, dword ptr [eax + 0x26]
e34b7: ret      
e34b8: mov      eax, dword ptr [eax + 8]
e34bb: mov      eax, dword ptr [eax*4 + 0x187b6c]
e34c2: mov      ebx, dword ptr [eax + 4]
e34c5: mov      ecx, dword ptr [eax + 0xc]
e34c8: mov      edx, dword ptr [eax + 0x14]
e34cb: mov      dword ptr [esi], ebx
e34cd: mov      dword ptr [esi + 4], ecx
e34d0: mov      dword ptr [esi + 8], edx
e34d3: mov      ebx, dword ptr [eax + 8]
e34d6: mov      ecx, dword ptr [eax + 0x10]
e34d9: mov      edx, dword ptr [eax + 0x18]
e34dc: mov      dword ptr [edi], ebx
e34de: mov      dword ptr [edi + 4], ecx
e34e1: mov      dword ptr [edi + 8], edx
e34e4: ret      
e34e5: add      byte ptr [eax], al
e34e7: add      byte ptr [eax], al
e34e9: add      byte ptr [eax], al
e34eb: add      byte ptr [eax], al
e34ed: add      byte ptr [eax], al
e34ef: add      byte ptr [ebp - 0x3a], dl
e34f2: add      eax, 0x1843b0
e34f7: add      bh, al
e34f9: add      eax, 0x1854bc
e34fe: add      byte ptr [eax], al
e3500: add      byte ptr [eax], al
e3502: mov      dword ptr [0x1854c0], 0
e350c: mov      dword ptr [0x1855e8], 0
e3516: mov      eax, dword ptr [0x1855e0]
e351b: mov      dword ptr [0x1855e4], eax
e3520: cmp      dword ptr [0x1850ac], 0
e3527: jne      0xe352e
e3529: call     0xe48e8
e352e: mov      dword ptr [0x2925ec], 0x2925f0
e3538: mov      dword ptr [0x2925ec], 0x2925f0
e3542: wait     
e3543: fninit   
e3545: fldcw    word ptr [0x18437e]
e354b: mov      dword ptr [0x2dbbf4], 0
e3555: mov      dword ptr [0x2dbbf8], 0
e355f: mov      dword ptr [0x2dbbfc], 0
e3569: mov      eax, 0x1843cc
e356e: mov      ebx, 0x1843f0
e3573: call     0xe336b
e3578: mov      eax, dword ptr [0x1843d0]
e357d: mov      ebx, dword ptr [0x1843dc]
e3583: call     0xe315f
e3588: mov      ebx, 0x1843cc
e358d: mov      edi, 0x184480
e3592: call     0xe2f6f
e3597: mov      eax, dword ptr [0x1843e4]
e359c: mov      ebx, dword ptr [0x1843ec]
e35a2: call     0xe315f
e35a7: neg      eax
e35a9: mov      ebx, 0x1843cc
e35ae: mov      edi, 0x1844c8
e35b3: call     0xe2e94
e35b8: pop      ebp
e35b9: ret      
e35ba: push     ebp
e35bb: wait     
e35bc: fninit   
e35be: fldcw    word ptr [0x18437c]
e35c4: pop      ebp
e35c5: ret      
e35c6: mov      eax, 0x272c00
e35cb: mov      dword ptr [0x184554], eax
e35d0: mov      dword ptr [0x184558], eax
e35d5: mov      dword ptr [eax], 0x274b40
e35db: mov      eax, 0x282600
e35e0: mov      dword ptr [0x18455c], eax
e35e5: mov      dword ptr [0x184560], eax
e35ea: mov      dword ptr [eax], 0x284540
e35f0: ret      
e35f1: push     ebp
e35f2: mov      eax, dword ptr [0x184554]
e35f7: mov      ebx, dword ptr [0x184558]
e35fd: call     0xe3aa2
e3602: pop      ebp
e3603: ret      
e3604: push     ebp
e3605: mov      eax, dword ptr [0x18455c]
e360a: mov      ebx, dword ptr [0x184560]
e3610: call     0xe39d6
e3615: mov      eax, dword ptr [0x18455c]
e361a: mov      ebx, dword ptr [0x184560]
e3620: call     0xe3aa2
e3625: pop      ebp
e3626: ret      
e3627: test     eax, eax
e3629: jle      0xe364f
e362b: mov      dword ptr [0x272bc8], ebx
e3631: imul     ebx
e3633: add      eax, esi
e3635: mov      dword ptr [0x272bcc], eax
e363a: push     esi
e363b: call     0xe3650
e3640: pop      esi
e3641: add      esi, dword ptr [0x272bc8]
e3647: cmp      esi, dword ptr [0x272bcc]
e364d: jne      0xe363a
e364f: ret      
e3650: push     ebp
e3651: mov      edx, dword ptr [esi + 8]
e3654: mov      edx, dword ptr [edx*4 + 0x187b6c]
e365b: mov      dword ptr [0x1845a4], edx
e3661: mov      ebp, dword ptr [edx]
e3663: mov      eax, dword ptr [esi + 0x10]
e3666: mov      ebx, dword ptr [esi + 0x14]
e3669: mov      ecx, dword ptr [esi + 0x18]
e366c: sub      eax, dword ptr [0x1843b4]
e3672: sub      ebx, dword ptr [0x1843b8]
e3678: sub      ecx, dword ptr [0x1843bc]
e367e: lea      edi, [eax + ebp]
e3681: cmp      edi, dword ptr [0x1855a0]
e3687: jl       0xe3906
e368d: lea      edi, [ebx + ebp]
e3690: cmp      edi, dword ptr [0x1855a4]
e3696: jl       0xe3906
e369c: lea      edi, [ecx + ebp]
e369f: cmp      edi, dword ptr [0x1855a8]
e36a5: jl       0xe3906
e36ab: neg      ebp
e36ad: lea      edi, [eax + ebp]
e36b0: cmp      edi, dword ptr [0x185594]
e36b6: jg       0xe3906
e36bc: lea      edi, [ebx + ebp]
e36bf: cmp      edi, dword ptr [0x185598]
e36c5: jg       0xe3906
e36cb: lea      edi, [ecx + ebp]
e36ce: cmp      edi, dword ptr [0x18559c]
e36d4: jg       0xe3906
e36da: mov      dword ptr [0x272bd0], eax
e36df: mov      dword ptr [0x272bd4], ebx
e36e5: mov      dword ptr [0x272bd8], ecx
e36eb: mov      ebx, dword ptr [0x184560]
e36f1: test     word ptr [edx + 0x20], 1
e36f7: je       0xe36ff
e36f9: mov      ebx, dword ptr [0x184558]
e36ff: mov      edi, dword ptr [ebx]
e3701: mov      eax, dword ptr [0x1843d0]
e3706: imul     dword ptr [0x272bd0]
e370c: mov      ecx, eax
e370e: mov      ebp, edx
e3710: mov      eax, dword ptr [0x1843dc]
e3715: imul     dword ptr [0x272bd4]
e371b: add      ecx, eax
e371d: adc      ebp, edx
e371f: mov      eax, dword ptr [0x1843e8]
e3724: imul     dword ptr [0x272bd8]
e372a: add      eax, ecx
e372c: adc      edx, ebp
e372e: shrd     eax, edx, 0xe
e3732: mov      dword ptr [edi + 4], eax
e3735: mov      ebx, dword ptr [0x1845a4]
e373b: mov      ebp, dword ptr [edi + 4]
e373e: sub      ebp, dword ptr [ebx]
e3740: cmp      ebp, dword ptr [0x185584]
e3746: jg       0xe3906
e374c: mov      ebp, dword ptr [edi + 4]
e374f: add      ebp, dword ptr [ebx]
e3751: cmp      ebp, dword ptr [0x185574]
e3757: jl       0xe3906
e375d: mov      byte ptr [edi + 0x10], 0
e3761: mov      eax, dword ptr [0x1843cc]
e3766: imul     dword ptr [0x272bd0]
e376c: mov      ecx, eax
e376e: mov      ebp, edx
e3770: mov      eax, dword ptr [0x1843d8]
e3775: imul     dword ptr [0x272bd4]
e377b: add      ecx, eax
e377d: adc      ebp, edx
e377f: mov      eax, dword ptr [0x1843e4]
e3784: imul     dword ptr [0x272bd8]
e378a: add      eax, ecx
e378c: adc      edx, ebp
e378e: shrd     eax, edx, 0xe
e3792: mov      dword ptr [edi], eax
e3794: mov      eax, dword ptr [edi + 4]
e3797: imul     dword ptr [0x1855b4]
e379d: shrd     eax, edx, 0x10
e37a1: mov      ecx, eax
e37a3: mov      ebp, dword ptr [edi]
e37a5: test     ebp, ebp
e37a7: jg       0xe37ab
e37a9: neg      ebp
e37ab: mov      eax, dword ptr [ebx]
e37ad: imul     dword ptr [0x1855ac]
e37b3: shrd     eax, edx, 0x10
e37b7: sub      ebp, eax
e37b9: cmp      ebp, ecx
e37bb: jge      0xe3906
e37c1: add      ebp, eax
e37c3: add      ebp, eax
e37c5: cmp      ebp, ecx
e37c7: jl       0xe3803
e37c9: or       byte ptr [edi + 0x10], 1
e37cd: mov      eax, dword ptr [0x1843d4]
e37d2: imul     dword ptr [0x272bd0]
e37d8: mov      ecx, eax
e37da: mov      ebp, edx
e37dc: mov      eax, dword ptr [0x1843e0]
e37e1: imul     dword ptr [0x272bd4]
e37e7: add      ecx, eax
e37e9: adc      ebp, edx
e37eb: mov      eax, dword ptr [0x1843ec]
e37f0: imul     dword ptr [0x272bd8]
e37f6: add      eax, ecx
e37f8: adc      edx, ebp
e37fa: shrd     eax, edx, 0xe
e37fe: mov      dword ptr [edi + 8], eax
e3801: jmp      0xe3871
e3803: mov      eax, dword ptr [0x1843d4]
e3808: imul     dword ptr [0x272bd0]
e380e: mov      ecx, eax
e3810: mov      ebp, edx
e3812: mov      eax, dword ptr [0x1843e0]
e3817: imul     dword ptr [0x272bd4]
e381d: add      ecx, eax
e381f: adc      ebp, edx
e3821: mov      eax, dword ptr [0x1843ec]
e3826: imul     dword ptr [0x272bd8]
e382c: add      eax, ecx
e382e: adc      edx, ebp
e3830: shrd     eax, edx, 0xe
e3834: mov      dword ptr [edi + 8], eax
e3837: mov      eax, dword ptr [edi + 4]
e383a: imul     dword ptr [0x1855b8]
e3840: shrd     eax, edx, 0x10
e3844: mov      ecx, eax
e3846: mov      ebp, dword ptr [edi + 8]
e3849: test     ebp, ebp
e384b: jg       0xe384f
e384d: neg      ebp
e384f: mov      eax, dword ptr [ebx]
e3851: imul     dword ptr [0x1855b0]
e3857: shrd     eax, edx, 0x10
e385b: sub      ebp, eax
e385d: cmp      ebp, ecx
e385f: jge      0xe3906
e3865: add      ebp, eax
e3867: add      ebp, eax
e3869: cmp      ebp, ecx
e386b: jl       0xe3871
e386d: or       byte ptr [edi + 0x10], 1
e3871: mov      ebp, dword ptr [edi + 4]
e3874: add      ebp, dword ptr [ebx]
e3876: cmp      ebp, dword ptr [0x185584]
e387c: jg       0xe388b
e387e: mov      ebp, dword ptr [edi + 4]
e3881: sub      ebp, dword ptr [ebx]
e3883: cmp      ebp, dword ptr [0x185574]
e3889: jge      0xe388f
e388b: or       byte ptr [edi + 0x10], 2
e388f: mov      eax, dword ptr [0x1845a4]
e3894: mov      eax, dword ptr [eax + 0x1c]
e3897: add      eax, dword ptr [edi + 4]
e389a: imul     eax
e389c: mov      ebx, eax
e389e: mov      ecx, edx
e38a0: mov      eax, dword ptr [edi]
e38a2: imul     eax
e38a4: add      ebx, eax
e38a6: adc      ecx, edx
e38a8: mov      eax, dword ptr [edi + 8]
e38ab: imul     eax
e38ad: add      eax, ebx
e38af: adc      edx, ecx
e38b1: mov      dword ptr [edi + 0x18], eax
e38b4: mov      dword ptr [edi + 0x14], edx
e38b7: mov      dword ptr [edi + 0xc], esi
e38ba: add      edi, 0x1c
e38bd: mov      ebx, dword ptr [0x1845a4]
e38c3: test     word ptr [ebx + 0x20], 1
e38c9: je       0xe38e6
e38cb: mov      ebx, dword ptr [0x184558]
e38d1: add      ebx, 4
e38d4: cmp      ebx, 0x274b40
e38da: jge      0xe3906
e38dc: mov      dword ptr [0x184558], ebx
e38e2: mov      dword ptr [ebx], edi
e38e4: jmp      0xe38ff
e38e6: mov      ebx, dword ptr [0x184560]
e38ec: add      ebx, 4
e38ef: cmp      ebx, 0x284540
e38f5: jge      0xe3906
e38f7: mov      dword ptr [0x184560], ebx
e38fd: mov      dword ptr [ebx], edi
e38ff: mov      eax, 1
e3904: pop      ebp
e3905: ret      
e3906: sub      eax, eax
e3908: pop      ebp
e3909: ret      
e390a: lea      esi, [ebx - 4]
e390d: mov      ebx, eax
e390f: cmp      esi, ebx
e3911: jle      0xe3984
e3913: mov      eax, esi
e3915: sub      eax, ebx
e3917: cmp      eax, 0x24
e391a: jle      0xe3985
e391c: push     esi
e391d: mov      ecx, ebx
e391f: sar      eax, 3
e3922: mov      edi, dword ptr [ebx + eax*4]
e3925: mov      eax, dword ptr [edi + 0x14]
e3928: mov      edx, dword ptr [edi + 0x18]
e392b: mov      edi, dword ptr [ebx]
e392d: cmp      dword ptr [edi + 0x14], eax
e3930: jl       0xe3943
e3932: je       0xe3939
e3934: add      ebx, 4
e3937: jmp      0xe392b
e3939: cmp      dword ptr [edi + 0x18], edx
e393c: jbe      0xe3943
e393e: add      ebx, 4
e3941: jmp      0xe392b
e3943: mov      edi, dword ptr [esi]
e3945: cmp      eax, dword ptr [edi + 0x14]
e3948: jl       0xe395b
e394a: je       0xe3951
e394c: sub      esi, 4
e394f: jmp      0xe3943
e3951: cmp      edx, dword ptr [edi + 0x18]
e3954: jbe      0xe395b
e3956: sub      esi, 4
e3959: jmp      0xe3943
e395b: cmp      ebx, esi
e395d: jg       0xe3969
e395f: xchg     dword ptr [ebx], edi
e3961: mov      dword ptr [esi], edi
e3963: add      ebx, 4
e3966: sub      esi, 4
e3969: cmp      ebx, esi
e396b: jle      0xe392b
e396d: cmp      ecx, esi
e396f: jge      0xe397a
e3971: push     ebx
e3972: mov      ebx, ecx
e3974: call     0xe3913
e3979: pop      ebx
e397a: pop      esi
e397b: cmp      ebx, esi
e397d: jge      0xe3984
e397f: call     0xe3913
e3984: ret      
e3985: mov      ecx, ebx
e3987: mov      edi, dword ptr [ebx]
e3989: mov      eax, dword ptr [edi + 0x14]
e398c: mov      edx, dword ptr [edi + 0x18]
e398f: add      ebx, 4
e3992: mov      edi, dword ptr [ebx]
e3994: cmp      dword ptr [edi + 0x14], eax
e3997: jg       0xe39ac
e3999: je       0xe39a1
e399b: cmp      ebx, esi
e399d: jne      0xe3987
e399f: jmp      0xe39d5
e39a1: cmp      dword ptr [edi + 0x18], edx
e39a4: ja       0xe39ac
e39a6: cmp      ebx, esi
e39a8: jne      0xe3987
e39aa: jmp      0xe39d5
e39ac: push     ebx
e39ad: mov      ebp, edi
e39af: mov      eax, dword ptr [edi + 0x14]
e39b2: mov      edx, dword ptr [edi + 0x18]
e39b5: sub      ebx, 4
e39b8: cmp      ebx, ecx
e39ba: jl       0xe39cd
e39bc: mov      edi, dword ptr [ebx]
e39be: mov      dword ptr [ebx + 4], edi
e39c1: cmp      dword ptr [edi + 0x14], eax
e39c4: jl       0xe39b5
e39c6: jne      0xe39cd
e39c8: cmp      dword ptr [edi + 0x18], edx
e39cb: jb       0xe39b5
e39cd: mov      dword ptr [ebx + 4], ebp
e39d0: pop      ebx
e39d1: cmp      ebx, esi
e39d3: jne      0xe3987
e39d5: ret      
e39d6: lea      esi, [ebx - 4]
e39d9: mov      ebx, eax
e39db: cmp      esi, ebx
e39dd: jle      0xe3a50
e39df: mov      eax, esi
e39e1: sub      eax, ebx
e39e3: cmp      eax, 0x24
e39e6: jle      0xe3a51
e39e8: push     esi
e39e9: mov      ecx, ebx
e39eb: sar      eax, 3
e39ee: mov      edi, dword ptr [ebx + eax*4]
e39f1: mov      eax, dword ptr [edi + 0x14]
e39f4: mov      edx, dword ptr [edi + 0x18]
e39f7: mov      edi, dword ptr [ebx]
e39f9: cmp      dword ptr [edi + 0x14], eax
e39fc: jg       0xe3a0f
e39fe: je       0xe3a05
e3a00: add      ebx, 4
e3a03: jmp      0xe39f7
e3a05: cmp      dword ptr [edi + 0x18], edx
e3a08: jae      0xe3a0f
e3a0a: add      ebx, 4
e3a0d: jmp      0xe39f7
e3a0f: mov      edi, dword ptr [esi]
e3a11: cmp      eax, dword ptr [edi + 0x14]
e3a14: jg       0xe3a27
e3a16: je       0xe3a1d
e3a18: sub      esi, 4
e3a1b: jmp      0xe3a0f
e3a1d: cmp      edx, dword ptr [edi + 0x18]
e3a20: jae      0xe3a27
e3a22: sub      esi, 4
e3a25: jmp      0xe3a0f
e3a27: cmp      ebx, esi
e3a29: jg       0xe3a35
e3a2b: xchg     dword ptr [ebx], edi
e3a2d: mov      dword ptr [esi], edi
e3a2f: add      ebx, 4
e3a32: sub      esi, 4
e3a35: cmp      ebx, esi
e3a37: jle      0xe39f7
e3a39: cmp      ecx, esi
e3a3b: jge      0xe3a46
e3a3d: push     ebx
e3a3e: mov      ebx, ecx
e3a40: call     0xe39df
e3a45: pop      ebx
e3a46: pop      esi
e3a47: cmp      ebx, esi
e3a49: jge      0xe3a50
e3a4b: call     0xe39df
e3a50: ret      
e3a51: mov      ecx, ebx
e3a53: mov      edi, dword ptr [ebx]
e3a55: mov      eax, dword ptr [edi + 0x14]
e3a58: mov      edx, dword ptr [edi + 0x18]
e3a5b: add      ebx, 4
e3a5e: mov      edi, dword ptr [ebx]
e3a60: cmp      dword ptr [edi + 0x14], eax
e3a63: jl       0xe3a78
e3a65: je       0xe3a6d
e3a67: cmp      ebx, esi
e3a69: jne      0xe3a53
e3a6b: jmp      0xe3aa1
e3a6d: cmp      dword ptr [edi + 0x18], edx
e3a70: jb       0xe3a78
e3a72: cmp      ebx, esi
e3a74: jne      0xe3a53
e3a76: jmp      0xe3aa1
e3a78: push     ebx
e3a79: mov      ebp, edi
e3a7b: mov      eax, dword ptr [edi + 0x14]
e3a7e: mov      edx, dword ptr [edi + 0x18]
e3a81: sub      ebx, 4
e3a84: cmp      ebx, ecx
e3a86: jl       0xe3a99
e3a88: mov      edi, dword ptr [ebx]
e3a8a: mov      dword ptr [ebx + 4], edi
e3a8d: cmp      dword ptr [edi + 0x14], eax
e3a90: jg       0xe3a81
e3a92: jne      0xe3a99
e3a94: cmp      dword ptr [edi + 0x18], edx
e3a97: ja       0xe3a81
e3a99: mov      dword ptr [ebx + 4], ebp
e3a9c: pop      ebx
e3a9d: cmp      ebx, esi
e3a9f: jne      0xe3a53
e3aa1: ret      
e3aa2: cmp      dword ptr [0x1850ac], 0
e3aa9: je       0xe3abb
e3aab: cmp      byte ptr [0x1843b0], 0
e3ab2: jne      0xe3abb
e3ab4: mov      byte ptr [0x1843b0], 1
e3abb: cmp      eax, ebx
e3abd: je       0xe3b85
e3ac3: mov      esi, dword ptr [eax]
e3ac5: mov      edx, dword ptr [esi + 0xc]
e3ac8: push     eax
e3ac9: push     ebx
e3aca: mov      al, byte ptr [esi + 0x10]
e3acd: mov      byte ptr [0x184594], al
e3ad2: mov      eax, dword ptr [esi]
e3ad4: mov      ebx, dword ptr [esi + 4]
e3ad7: mov      ecx, dword ptr [esi + 8]
e3ada: mov      dword ptr [0x184588], eax
e3adf: mov      dword ptr [0x18458c], ebx
e3ae5: mov      dword ptr [0x184590], ecx
e3aeb: mov      eax, dword ptr [esi + 0x14]
e3aee: mov      ebx, dword ptr [esi + 0x18]
e3af1: mov      dword ptr [0x184598], eax
e3af6: mov      dword ptr [0x18459c], ebx
e3afc: mov      dword ptr [0x1845a8], edx
e3b02: mov      eax, dword ptr [edx + 8]
e3b05: mov      eax, dword ptr [eax*4 + 0x187b6c]
e3b0c: test     eax, eax
e3b0e: je       0xe3b78
e3b10: mov      dword ptr [0x1845a4], eax
e3b15: sub      eax, eax
e3b17: mov      al, byte ptr [0x184594]
e3b1c: mov      eax, dword ptr [eax*4 + 0x184650]
e3b23: mov      dword ptr [0x184550], eax
e3b28: mov      ebx, dword ptr [0x1845a4]
e3b2e: mov      ebx, dword ptr [ebx]
e3b30: mov      eax, 0x29203c
e3b35: cmp      ebx, 0x5dc0
e3b3b: jle      0xe3b4f
e3b3d: mov      eax, 0x29203c
e3b42: cmp      ebx, 0x13880
e3b48: jle      0xe3b4f
e3b4a: mov      eax, 0x29203c
e3b4f: mov      dword ptr [0x29203c], eax
e3b54: mov      esi, dword ptr [0x1845a4]
e3b5a: add      esi, 0x32
e3b5d: movsx    ebx, word ptr [esi]
e3b60: add      esi, 2
e3b63: test     ebx, ebx
e3b65: jl       0xe3b78
e3b67: push     esi
e3b68: mov      eax, dword ptr [esi]
e3b6a: add      esi, eax
e3b6c: call     dword ptr [ebx + 0x1845b0]
e3b72: pop      esi
e3b73: add      esi, 4
e3b76: jmp      0xe3b5d
e3b78: pop      ebx
e3b79: pop      eax
e3b7a: add      eax, 4
e3b7d: cmp      eax, ebx
e3b7f: jne      0xe3ac3
e3b85: ret      
e3b86: cmp      dword ptr [0x1845ac], 0
e3b8d: jne      0xe3b99
e3b8f: add      dword ptr [0x184550], 0xb0
e3b99: ret      
e3b9a: add      dword ptr [0x184550], 0xb0
e3ba4: mov      dword ptr [0x1845ac], 1
e3bae: ret      
e3baf: inc      dword ptr [0x29203c]
e3bb5: mov      edx, esi
e3bb7: movsx    eax, word ptr [edx]
e3bba: add      edx, 2
e3bbd: test     eax, eax
e3bbf: jl       0xe3bc8
e3bc1: call     0xe3c12
e3bc6: jmp      0xe3bcd
e3bc8: call     0xe3bce
e3bcd: ret      
e3bce: movsx    ebx, word ptr [edx + 6]
e3bd2: add      ebx, edx
e3bd4: movsx    eax, word ptr [edx]
e3bd7: test     eax, eax
e3bd9: jge      0xe3bee
e3bdb: neg      eax
e3bdd: add      eax, dword ptr [0x184568]
e3be3: mov      ebp, dword ptr [eax*4 + 0x26bd0c]
e3bea: neg      ebp
e3bec: jmp      0xe3bfb
e3bee: add      eax, dword ptr [0x184568]
e3bf4: mov      ebp, dword ptr [eax*4 + 0x26bd0c]
e3bfb: add      edx, 8
e3bfe: sub      ebp, dword ptr [edx - 6]
e3c01: jge      0xe3c05
e3c03: xchg     ebx, edx
e3c05: push     ebx
e3c06: call     0xe3bb7
e3c0b: pop      edx
e3c0c: call     0xe3bb7
e3c11: ret      
e3c12: add      dword ptr [0x2dbbf4], eax
e3c18: push     eax
e3c19: movsx    eax, word ptr [edx + 2]
e3c1d: test     eax, eax
e3c1f: jg       0xe3c36
e3c21: je       0xe3c48
e3c23: neg      eax
e3c25: add      eax, dword ptr [0x184568]
e3c2b: mov      ebp, dword ptr [eax*4 + 0x26bd0c]
e3c32: neg      ebp
e3c34: jmp      0xe3c43
e3c36: add      eax, dword ptr [0x184568]
e3c3c: mov      ebp, dword ptr [eax*4 + 0x26bd0c]
e3c43: sub      ebp, dword ptr [edx + 4]
e3c46: jge      0xe3c60
e3c48: inc      dword ptr [0x2dbbf8]
e3c4e: push     edx
e3c4f: sub      ebx, ebx
e3c51: mov      bx, word ptr [edx]
e3c54: add      edx, 0xc
e3c57: add      ebx, dword ptr [0x184550]
e3c5d: call     dword ptr [ebx]
e3c5f: pop      edx
e3c60: sub      eax, eax
e3c62: mov      ax, word ptr [edx + 8]
e3c66: add      edx, eax
e3c68: pop      eax
e3c69: dec      eax
e3c6a: jne      0xe3c18
e3c6c: ret      
e3c6d: sub      esp, 0x5c
e3c70: mov      ecx, 0x17
e3c75: mov      esi, 0x184550
e3c7a: mov      esp, edi
e3c7c: rep movsd dword ptr es:[edi], dword ptr [esi]
e3c7e: mov      eax, dword ptr [0x184558]
e3c83: mov      dword ptr [0x184554], eax
e3c88: mov      eax, dword ptr [0x184560]
e3c8d: mov      dword ptr [0x18455c], eax
e3c92: mov      eax, dword ptr [0x184578]
e3c97: add      dword ptr [0x184564], eax
e3c9d: mov      eax, dword ptr [0x18457c]
e3ca2: add      dword ptr [0x184568], eax
e3ca8: mov      eax, dword ptr [0x184574]
e3cad: add      dword ptr [0x18456c], eax
e3cb3: push     esi
e3cb4: call     0xe3650
e3cb9: pop      esi
e3cba: mov      eax, dword ptr [esi]
e3cbc: add      esi, eax
e3cbe: test     eax, eax
e3cc0: jne      0xe3cb3
e3cc2: mov      eax, dword ptr [0x184554]
e3cc7: mov      ebx, dword ptr [0x184558]
e3ccd: call     0xe3aa2
e3cd2: mov      eax, dword ptr [0x18455c]
e3cd7: mov      ebx, dword ptr [0x184560]
e3cdd: call     0xe39d6
e3ce2: mov      eax, dword ptr [0x18455c]
e3ce7: mov      ebx, dword ptr [0x184560]
e3ced: call     0xe3aa2
e3cf2: mov      esi, esp
e3cf4: mov      edi, 0x184550
e3cf9: mov      ecx, 0x17
e3cfe: rep movsd dword ptr es:[edi], dword ptr [esi]
e3d00: add      esp, 0x5c
e3d03: ret      
e3d04: ret      
e3d05: call     0xe42be
e3d0a: jne      0xe42b5
e3d10: ret      
e3d11: test     byte ptr [0x184594], 2
e3d18: je       0xe3df5
e3d1e: mov      esi, dword ptr [0x1845a4]
e3d24: mov      ebx, dword ptr [0x184584]
e3d2a: sub      ebp, ebp
e3d2c: sub      eax, eax
e3d2e: cmp      dword ptr [ebx + 4], ebp
e3d31: setge    al
e3d34: push     dword ptr [esi + eax*4 + 4]
e3d38: cmp      dword ptr [ebx + 0x10], ebp
e3d3b: setge    al
e3d3e: push     dword ptr [esi + eax*4 + 0xc]
e3d42: cmp      dword ptr [ebx + 0x1c], ebp
e3d45: setge    al
e3d48: push     dword ptr [esi + eax*4 + 0x14]
e3d4c: mov      eax, dword ptr [esp + 8]
e3d50: imul     dword ptr [ebx + 4]
e3d53: mov      ecx, eax
e3d55: mov      ebp, edx
e3d57: mov      eax, dword ptr [esp + 4]
e3d5b: imul     dword ptr [ebx + 0x10]
e3d5e: add      ecx, eax
e3d60: adc      ebp, edx
e3d62: mov      eax, dword ptr [esp]
e3d65: imul     dword ptr [ebx + 0x1c]
e3d68: add      eax, ecx
e3d6a: adc      edx, ebp
e3d6c: shrd     eax, edx, 0xe
e3d70: add      eax, dword ptr [0x18458c]
e3d76: mov      eax, eax
e3d78: add      esp, 0xc
e3d7b: cmp      eax, dword ptr [0x185574]
e3d81: jl       0xe42b5
e3d87: mov      esi, dword ptr [0x1845a4]
e3d8d: mov      ebx, dword ptr [0x184584]
e3d93: sub      ebp, ebp
e3d95: sub      eax, eax
e3d97: cmp      dword ptr [ebx + 4], ebp
e3d9a: setl     al
e3d9d: push     dword ptr [esi + eax*4 + 4]
e3da1: cmp      dword ptr [ebx + 0x10], ebp
e3da4: setl     al
e3da7: push     dword ptr [esi + eax*4 + 0xc]
e3dab: cmp      dword ptr [ebx + 0x1c], ebp
e3dae: setl     al
e3db1: push     dword ptr [esi + eax*4 + 0x14]
e3db5: mov      eax, dword ptr [esp + 8]
e3db9: imul     dword ptr [ebx + 4]
e3dbc: mov      ecx, eax
e3dbe: mov      ebp, edx
e3dc0: mov      eax, dword ptr [esp + 4]
e3dc4: imul     dword ptr [ebx + 0x10]
e3dc7: add      ecx, eax
e3dc9: adc      ebp, edx
e3dcb: mov      eax, dword ptr [esp]
e3dce: imul     dword ptr [ebx + 0x1c]
e3dd1: add      eax, ecx
e3dd3: adc      edx, ebp
e3dd5: shrd     eax, edx, 0xe
e3dd9: add      eax, dword ptr [0x18458c]
e3ddf: mov      eax, eax
e3de1: add      esp, 0xc
e3de4: cmp      eax, dword ptr [0x185584]
e3dea: jg       0xe42b5
e3df0: jmp      0xe42b4
e3df5: cmp      byte ptr [0x184594], 1
e3dfc: jne      0xe42b4
e3e02: mov      esi, dword ptr [0x1845a4]
e3e08: mov      ebx, dword ptr [0x184584]
e3e0e: sub      ebp, ebp
e3e10: sub      eax, eax
e3e12: cmp      dword ptr [ebx], ebp
e3e14: setge    al
e3e17: push     dword ptr [esi + eax*4 + 4]
e3e1b: push     dword ptr [esi + 0xc]
e3e1e: cmp      dword ptr [ebx + 0x18], ebp
e3e21: setge    al
e3e24: push     dword ptr [esi + eax*4 + 0x14]
e3e28: mov      eax, dword ptr [esp + 8]
e3e2c: imul     dword ptr [ebx]
e3e2e: mov      ecx, eax
e3e30: mov      ebp, edx
e3e32: mov      eax, dword ptr [esp + 4]
e3e36: imul     dword ptr [ebx + 0xc]
e3e39: add      ecx, eax
e3e3b: adc      ebp, edx
e3e3d: mov      eax, dword ptr [esp]
e3e40: imul     dword ptr [ebx + 0x18]
e3e43: add      eax, ecx
e3e45: adc      edx, ebp
e3e47: shrd     eax, edx, 0xe
e3e4b: add      eax, dword ptr [0x184588]
e3e51: mov      dword ptr [0x29200c], eax
e3e56: mov      eax, dword ptr [esp + 8]
e3e5a: imul     dword ptr [ebx + 4]
e3e5d: mov      ecx, eax
e3e5f: mov      ebp, edx
e3e61: mov      eax, dword ptr [esp + 4]
e3e65: imul     dword ptr [ebx + 0x10]
e3e68: add      ecx, eax
e3e6a: adc      ebp, edx
e3e6c: mov      eax, dword ptr [esp]
e3e6f: imul     dword ptr [ebx + 0x1c]
e3e72: add      eax, ecx
e3e74: adc      edx, ebp
e3e76: shrd     eax, edx, 0xe
e3e7a: add      eax, dword ptr [0x18458c]
e3e80: mov      dword ptr [0x292010], eax
e3e85: mov      eax, dword ptr [esi + 0x10]
e3e88: mov      dword ptr [esp + 4], eax
e3e8c: mov      eax, dword ptr [esp + 8]
e3e90: imul     dword ptr [ebx]
e3e92: mov      ecx, eax
e3e94: mov      ebp, edx
e3e96: mov      eax, dword ptr [esp + 4]
e3e9a: imul     dword ptr [ebx + 0xc]
e3e9d: add      ecx, eax
e3e9f: adc      ebp, edx
e3ea1: mov      eax, dword ptr [esp]
e3ea4: imul     dword ptr [ebx + 0x18]
e3ea7: add      eax, ecx
e3ea9: adc      edx, ebp
e3eab: shrd     eax, edx, 0xe
e3eaf: add      eax, dword ptr [0x184588]
e3eb5: mov      dword ptr [0x292018], eax
e3eba: mov      eax, dword ptr [esp + 8]
e3ebe: imul     dword ptr [ebx + 4]
e3ec1: mov      ecx, eax
e3ec3: mov      ebp, edx
e3ec5: mov      eax, dword ptr [esp + 4]
e3ec9: imul     dword ptr [ebx + 0x10]
e3ecc: add      ecx, eax
e3ece: adc      ebp, edx
e3ed0: mov      eax, dword ptr [esp]
e3ed3: imul     dword ptr [ebx + 0x1c]
e3ed6: add      eax, ecx
e3ed8: adc      edx, ebp
e3eda: shrd     eax, edx, 0xe
e3ede: add      eax, dword ptr [0x18458c]
e3ee4: mov      dword ptr [0x29201c], eax
e3ee9: add      esp, 0xc
e3eec: mov      eax, dword ptr [0x29200c]
e3ef1: imul     dword ptr [0x185574]
e3ef7: idiv     dword ptr [0x292010]
e3efd: add      eax, dword ptr [0x185554]
e3f03: mov      ebp, eax
e3f05: mov      eax, dword ptr [0x292018]
e3f0a: imul     dword ptr [0x185574]
e3f10: idiv     dword ptr [0x29201c]
e3f16: add      eax, dword ptr [0x185554]
e3f1c: cmp      ebp, eax
e3f1e: jl       0xe3f22
e3f20: mov      eax, ebp
e3f22: test     eax, eax
e3f24: jl       0xe42b5
e3f2a: mov      esi, dword ptr [0x1845a4]
e3f30: mov      ebx, dword ptr [0x184584]
e3f36: sub      ebp, ebp
e3f38: sub      eax, eax
e3f3a: cmp      dword ptr [ebx], ebp
e3f3c: setl     al
e3f3f: push     dword ptr [esi + eax*4 + 4]
e3f43: push     dword ptr [esi + 0xc]
e3f46: cmp      dword ptr [ebx + 0x18], ebp
e3f49: setl     al
e3f4c: push     dword ptr [esi + eax*4 + 0x14]
e3f50: mov      eax, dword ptr [esp + 8]
e3f54: imul     dword ptr [ebx]
e3f56: mov      ecx, eax
e3f58: mov      ebp, edx
e3f5a: mov      eax, dword ptr [esp + 4]
e3f5e: imul     dword ptr [ebx + 0xc]
e3f61: add      ecx, eax
e3f63: adc      ebp, edx
e3f65: mov      eax, dword ptr [esp]
e3f68: imul     dword ptr [ebx + 0x18]
e3f6b: add      eax, ecx
e3f6d: adc      edx, ebp
e3f6f: shrd     eax, edx, 0xe
e3f73: add      eax, dword ptr [0x184588]
e3f79: mov      dword ptr [0x29200c], eax
e3f7e: mov      eax, dword ptr [esp + 8]
e3f82: imul     dword ptr [ebx + 4]
e3f85: mov      ecx, eax
e3f87: mov      ebp, edx
e3f89: mov      eax, dword ptr [esp + 4]
e3f8d: imul     dword ptr [ebx + 0x10]
e3f90: add      ecx, eax
e3f92: adc      ebp, edx
e3f94: mov      eax, dword ptr [esp]
e3f97: imul     dword ptr [ebx + 0x1c]
e3f9a: add      eax, ecx
e3f9c: adc      edx, ebp
e3f9e: shrd     eax, edx, 0xe
e3fa2: add      eax, dword ptr [0x18458c]
e3fa8: mov      dword ptr [0x292010], eax
e3fad: mov      eax, dword ptr [esi + 0x10]
e3fb0: mov      dword ptr [esp + 4], eax
e3fb4: mov      eax, dword ptr [esp + 8]
e3fb8: imul     dword ptr [ebx]
e3fba: mov      ecx, eax
e3fbc: mov      ebp, edx
e3fbe: mov      eax, dword ptr [esp + 4]
e3fc2: imul     dword ptr [ebx + 0xc]
e3fc5: add      ecx, eax
e3fc7: adc      ebp, edx
e3fc9: mov      eax, dword ptr [esp]
e3fcc: imul     dword ptr [ebx + 0x18]
e3fcf: add      eax, ecx
e3fd1: adc      edx, ebp
e3fd3: shrd     eax, edx, 0xe
e3fd7: add      eax, dword ptr [0x184588]
e3fdd: mov      dword ptr [0x292018], eax
e3fe2: mov      eax, dword ptr [esp + 8]
e3fe6: imul     dword ptr [ebx + 4]
e3fe9: mov      ecx, eax
e3feb: mov      ebp, edx
e3fed: mov      eax, dword ptr [esp + 4]
e3ff1: imul     dword ptr [ebx + 0x10]
e3ff4: add      ecx, eax
e3ff6: adc      ebp, edx
e3ff8: mov      eax, dword ptr [esp]
e3ffb: imul     dword ptr [ebx + 0x1c]
e3ffe: add      eax, ecx
e4000: adc      edx, ebp
e4002: shrd     eax, edx, 0xe
e4006: add      eax, dword ptr [0x18458c]
e400c: mov      dword ptr [0x29201c], eax
e4011: add      esp, 0xc
e4014: mov      eax, dword ptr [0x29200c]
e4019: imul     dword ptr [0x185574]
e401f: idiv     dword ptr [0x292010]
e4025: add      eax, dword ptr [0x185554]
e402b: mov      ebp, eax
e402d: mov      eax, dword ptr [0x292018]
e4032: imul     dword ptr [0x185574]
e4038: idiv     dword ptr [0x29201c]
e403e: add      eax, dword ptr [0x185554]
e4044: cmp      ebp, eax
e4046: jg       0xe404a
e4048: mov      eax, ebp
e404a: cmp      eax, dword ptr [0x18554c]
e4050: jg       0xe42b5
e4056: mov      esi, dword ptr [0x1845a4]
e405c: mov      ebx, dword ptr [0x184584]
e4062: sub      ebp, ebp
e4064: sub      eax, eax
e4066: cmp      dword ptr [ebx + 8], ebp
e4069: setge    al
e406c: push     dword ptr [esi + eax*4 + 4]
e4070: push     dword ptr [esi + 0xc]
e4073: cmp      dword ptr [ebx + 0x20], ebp
e4076: setge    al
e4079: push     dword ptr [esi + eax*4 + 0x14]
e407d: mov      eax, dword ptr [esp + 8]
e4081: imul     dword ptr [ebx + 4]
e4084: mov      ecx, eax
e4086: mov      ebp, edx
e4088: mov      eax, dword ptr [esp + 4]
e408c: imul     dword ptr [ebx + 0x10]
e408f: add      ecx, eax
e4091: adc      ebp, edx
e4093: mov      eax, dword ptr [esp]
e4096: imul     dword ptr [ebx + 0x1c]
e4099: add      eax, ecx
e409b: adc      edx, ebp
e409d: shrd     eax, edx, 0xe
e40a1: add      eax, dword ptr [0x18458c]
e40a7: mov      dword ptr [0x292010], eax
e40ac: mov      eax, dword ptr [esp + 8]
e40b0: imul     dword ptr [ebx + 8]
e40b3: mov      ecx, eax
e40b5: mov      ebp, edx
e40b7: mov      eax, dword ptr [esp + 4]
e40bb: imul     dword ptr [ebx + 0x14]
e40be: add      ecx, eax
e40c0: adc      ebp, edx
e40c2: mov      eax, dword ptr [esp]
e40c5: imul     dword ptr [ebx + 0x20]
e40c8: add      eax, ecx
e40ca: adc      edx, ebp
e40cc: shrd     eax, edx, 0xe
e40d0: add      eax, dword ptr [0x184590]
e40d6: mov      dword ptr [0x292014], eax
e40db: mov      eax, dword ptr [esi + 0x10]
e40de: mov      dword ptr [esp + 4], eax
e40e2: mov      eax, dword ptr [esp + 8]
e40e6: imul     dword ptr [ebx + 4]
e40e9: mov      ecx, eax
e40eb: mov      ebp, edx
e40ed: mov      eax, dword ptr [esp + 4]
e40f1: imul     dword ptr [ebx + 0x10]
e40f4: add      ecx, eax
e40f6: adc      ebp, edx
e40f8: mov      eax, dword ptr [esp]
e40fb: imul     dword ptr [ebx + 0x1c]
e40fe: add      eax, ecx
e4100: adc      edx, ebp
e4102: shrd     eax, edx, 0xe
e4106: add      eax, dword ptr [0x18458c]
e410c: mov      dword ptr [0x29201c], eax
e4111: mov      eax, dword ptr [esp + 8]
e4115: imul     dword ptr [ebx + 8]
e4118: mov      ecx, eax
e411a: mov      ebp, edx
e411c: mov      eax, dword ptr [esp + 4]
e4120: imul     dword ptr [ebx + 0x14]
e4123: add      ecx, eax
e4125: adc      ebp, edx
e4127: mov      eax, dword ptr [esp]
e412a: imul     dword ptr [ebx + 0x20]
e412d: add      eax, ecx
e412f: adc      edx, ebp
e4131: shrd     eax, edx, 0xe
e4135: add      eax, dword ptr [0x184590]
e413b: mov      dword ptr [0x292020], eax
e4140: add      esp, 0xc
e4143: mov      eax, dword ptr [0x292014]
e4148: imul     dword ptr [0x185574]
e414e: idiv     dword ptr [0x292010]
e4154: neg      eax
e4156: add      eax, dword ptr [0x185558]
e415c: mov      ebp, eax
e415e: mov      eax, dword ptr [0x292020]
e4163: imul     dword ptr [0x185574]
e4169: idiv     dword ptr [0x29201c]
e416f: neg      eax
e4171: add      eax, dword ptr [0x185558]
e4177: cmp      ebp, eax
e4179: jl       0xe417d
e417b: mov      eax, ebp
e417d: test     eax, eax
e417f: jl       0xe42b5
e4185: mov      esi, dword ptr [0x1845a4]
e418b: mov      ebx, dword ptr [0x184584]
e4191: sub      ebp, ebp
e4193: sub      eax, eax
e4195: cmp      dword ptr [ebx + 8], ebp
e4198: setl     al
e419b: push     dword ptr [esi + eax*4 + 4]
e419f: push     dword ptr [esi + 0xc]
e41a2: cmp      dword ptr [ebx + 0x20], ebp
e41a5: setl     al
e41a8: push     dword ptr [esi + eax*4 + 0x14]
e41ac: mov      eax, dword ptr [esp + 8]
e41b0: imul     dword ptr [ebx + 4]
e41b3: mov      ecx, eax
e41b5: mov      ebp, edx
e41b7: mov      eax, dword ptr [esp + 4]
e41bb: imul     dword ptr [ebx + 0x10]
e41be: add      ecx, eax
e41c0: adc      ebp, edx
e41c2: mov      eax, dword ptr [esp]
e41c5: imul     dword ptr [ebx + 0x1c]
e41c8: add      eax, ecx
e41ca: adc      edx, ebp
e41cc: shrd     eax, edx, 0xe
e41d0: add      eax, dword ptr [0x18458c]
e41d6: mov      dword ptr [0x292010], eax
e41db: mov      eax, dword ptr [esp + 8]
e41df: imul     dword ptr [ebx + 8]
e41e2: mov      ecx, eax
e41e4: mov      ebp, edx
e41e6: mov      eax, dword ptr [esp + 4]
e41ea: imul     dword ptr [ebx + 0x14]
e41ed: add      ecx, eax
e41ef: adc      ebp, edx
e41f1: mov      eax, dword ptr [esp]
e41f4: imul     dword ptr [ebx + 0x20]
e41f7: add      eax, ecx
e41f9: adc      edx, ebp
e41fb: shrd     eax, edx, 0xe
e41ff: add      eax, dword ptr [0x184590]
e4205: mov      dword ptr [0x292014], eax
e420a: mov      eax, dword ptr [esi + 0x10]
e420d: mov      dword ptr [esp + 4], eax
e4211: mov      eax, dword ptr [esp + 8]
e4215: imul     dword ptr [ebx + 4]
e4218: mov      ecx, eax
e421a: mov      ebp, edx
e421c: mov      eax, dword ptr [esp + 4]
e4220: imul     dword ptr [ebx + 0x10]
e4223: add      ecx, eax
e4225: adc      ebp, edx
e4227: mov      eax, dword ptr [esp]
e422a: imul     dword ptr [ebx + 0x1c]
e422d: add      eax, ecx
e422f: adc      edx, ebp
e4231: shrd     eax, edx, 0xe
e4235: add      eax, dword ptr [0x18458c]
e423b: mov      dword ptr [0x29201c], eax
e4240: mov      eax, dword ptr [esp + 8]
e4244: imul     dword ptr [ebx + 8]
e4247: mov      ecx, eax
e4249: mov      ebp, edx
e424b: mov      eax, dword ptr [esp + 4]
e424f: imul     dword ptr [ebx + 0x14]
e4252: add      ecx, eax
e4254: adc      ebp, edx
e4256: mov      eax, dword ptr [esp]
e4259: imul     dword ptr [ebx + 0x20]
e425c: add      eax, ecx
e425e: adc      edx, ebp
e4260: shrd     eax, edx, 0xe
e4264: add      eax, dword ptr [0x184590]
e426a: mov      dword ptr [0x292020], eax
e426f: add      esp, 0xc
e4272: mov      eax, dword ptr [0x292014]
e4277: imul     dword ptr [0x185574]
e427d: idiv     dword ptr [0x292010]
e4283: neg      eax
e4285: add      eax, dword ptr [0x185558]
e428b: mov      ebp, eax
e428d: mov      eax, dword ptr [0x292020]
e4292: imul     dword ptr [0x185574]
e4298: idiv     dword ptr [0x29201c]
e429e: neg      eax
e42a0: add      eax, dword ptr [0x185558]
e42a6: cmp      ebp, eax
e42a8: jg       0xe42ac
e42aa: mov      eax, ebp
e42ac: cmp      eax, dword ptr [0x185550]
e42b2: jg       0xe42b5
e42b4: ret      
e42b5: mov      dword ptr [esp + 4], 0x1847bc
e42bd: ret      
e42be: mov      eax, 0x80000001
e42c3: mov      ebx, 0x7fffffff
e42c8: mov      dword ptr [0x292028], eax
e42cd: mov      dword ptr [0x292024], ebx
e42d3: mov      dword ptr [0x292030], eax
e42d8: mov      dword ptr [0x29202c], ebx
e42de: mov      dword ptr [0x292038], eax
e42e3: mov      dword ptr [0x292034], ebx
e42e9: mov      edi, dword ptr [0x1845a4]
e42ef: sub      esp, 0xc
e42f2: mov      eax, dword ptr [edi + 4]
e42f5: mov      ebx, dword ptr [edi + 0xc]
e42f8: mov      ecx, dword ptr [edi + 0x14]
e42fb: mov      dword ptr [esp], eax
e42fe: mov      dword ptr [esp + 4], ebx
e4302: mov      dword ptr [esp + 8], ecx
e4306: mov      esi, esp
e4308: mov      ebx, dword ptr [0x184584]
e430e: call     0xe208a
e4313: add      eax, dword ptr [0x184588]
e4319: add      ebx, dword ptr [0x18458c]
e431f: add      ecx, dword ptr [0x184590]
e4325: cmp      ebx, dword ptr [0x292034]
e432b: jge      0xe4333
e432d: mov      dword ptr [0x292034], ebx
e4333: cmp      ebx, dword ptr [0x292038]
e4339: jle      0xe4341
e433b: mov      dword ptr [0x292038], ebx
e4341: cmp      ebx, dword ptr [0x185574]
e4347: jge      0xe434f
e4349: mov      ebx, dword ptr [0x185574]
e434f: imul     dword ptr [0x185574]
e4355: idiv     ebx
e4357: add      eax, dword ptr [0x185554]
e435d: cmp      eax, dword ptr [0x292024]
e4363: jge      0xe436a
e4365: mov      dword ptr [0x292024], eax
e436a: cmp      eax, dword ptr [0x292028]
e4370: jle      0xe4377
e4372: mov      dword ptr [0x292028], eax
e4377: mov      eax, ecx
e4379: imul     dword ptr [0x185574]
e437f: idiv     ebx
e4381: neg      eax
e4383: add      eax, dword ptr [0x185558]
e4389: cmp      eax, dword ptr [0x29202c]
e438f: jge      0xe4396
e4391: mov      dword ptr [0x29202c], eax
e4396: cmp      eax, dword ptr [0x292030]
e439c: jle      0xe43a3
e439e: mov      dword ptr [0x292030], eax
e43a3: mov      eax, dword ptr [edi + 8]
e43a6: mov      ebx, dword ptr [edi + 0xc]
e43a9: mov      ecx, dword ptr [edi + 0x14]
e43ac: mov      dword ptr [esp], eax
e43af: mov      dword ptr [esp + 4], ebx
e43b3: mov      dword ptr [esp + 8], ecx
e43b7: mov      esi, esp
e43b9: mov      ebx, dword ptr [0x184584]
e43bf: call     0xe208a
e43c4: add      eax, dword ptr [0x184588]
e43ca: add      ebx, dword ptr [0x18458c]
e43d0: add      ecx, dword ptr [0x184590]
e43d6: cmp      ebx, dword ptr [0x292034]
e43dc: jge      0xe43e4
e43de: mov      dword ptr [0x292034], ebx
e43e4: cmp      ebx, dword ptr [0x292038]
e43ea: jle      0xe43f2
e43ec: mov      dword ptr [0x292038], ebx
e43f2: cmp      ebx, dword ptr [0x185574]
e43f8: jge      0xe4400
e43fa: mov      ebx, dword ptr [0x185574]
e4400: imul     dword ptr [0x185574]
e4406: idiv     ebx
e4408: add      eax, dword ptr [0x185554]
e440e: cmp      eax, dword ptr [0x292024]
e4414: jge      0xe441b
e4416: mov      dword ptr [0x292024], eax
e441b: cmp      eax, dword ptr [0x292028]
e4421: jle      0xe4428
e4423: mov      dword ptr [0x292028], eax
e4428: mov      eax, ecx
e442a: imul     dword ptr [0x185574]
e4430: idiv     ebx
e4432: neg      eax
e4434: add      eax, dword ptr [0x185558]
e443a: cmp      eax, dword ptr [0x29202c]
e4440: jge      0xe4447
e4442: mov      dword ptr [0x29202c], eax
e4447: cmp      eax, dword ptr [0x292030]
e444d: jle      0xe4454
e444f: mov      dword ptr [0x292030], eax
e4454: mov      eax, dword ptr [edi + 4]
e4457: mov      ebx, dword ptr [edi + 0x10]
e445a: mov      ecx, dword ptr [edi + 0x14]
e445d: mov      dword ptr [esp], eax
e4460: mov      dword ptr [esp + 4], ebx
e4464: mov      dword ptr [esp + 8], ecx
e4468: mov      esi, esp
e446a: mov      ebx, dword ptr [0x184584]
e4470: call     0xe208a
e4475: add      eax, dword ptr [0x184588]
e447b: add      ebx, dword ptr [0x18458c]
e4481: add      ecx, dword ptr [0x184590]
e4487: cmp      ebx, dword ptr [0x292034]
e448d: jge      0xe4495
e448f: mov      dword ptr [0x292034], ebx
e4495: cmp      ebx, dword ptr [0x292038]
e449b: jle      0xe44a3
e449d: mov      dword ptr [0x292038], ebx
e44a3: cmp      ebx, dword ptr [0x185574]
e44a9: jge      0xe44b1
e44ab: mov      ebx, dword ptr [0x185574]
e44b1: imul     dword ptr [0x185574]
e44b7: idiv     ebx
e44b9: add      eax, dword ptr [0x185554]
e44bf: cmp      eax, dword ptr [0x292024]
e44c5: jge      0xe44cc
e44c7: mov      dword ptr [0x292024], eax
e44cc: cmp      eax, dword ptr [0x292028]
e44d2: jle      0xe44d9
e44d4: mov      dword ptr [0x292028], eax
e44d9: mov      eax, ecx
e44db: imul     dword ptr [0x185574]
e44e1: idiv     ebx
e44e3: neg      eax
e44e5: add      eax, dword ptr [0x185558]
e44eb: cmp      eax, dword ptr [0x29202c]
e44f1: jge      0xe44f8
e44f3: mov      dword ptr [0x29202c], eax
e44f8: cmp      eax, dword ptr [0x292030]
e44fe: jle      0xe4505
e4500: mov      dword ptr [0x292030], eax
e4505: mov      eax, dword ptr [edi + 8]
e4508: mov      ebx, dword ptr [edi + 0x10]
e450b: mov      ecx, dword ptr [edi + 0x14]
e450e: mov      dword ptr [esp], eax
e4511: mov      dword ptr [esp + 4], ebx
e4515: mov      dword ptr [esp + 8], ecx
e4519: mov      esi, esp
e451b: mov      ebx, dword ptr [0x184584]
e4521: call     0xe208a
e4526: add      eax, dword ptr [0x184588]
e452c: add      ebx, dword ptr [0x18458c]
e4532: add      ecx, dword ptr [0x184590]
e4538: cmp      ebx, dword ptr [0x292034]
e453e: jge      0xe4546
e4540: mov      dword ptr [0x292034], ebx
e4546: cmp      ebx, dword ptr [0x292038]
e454c: jle      0xe4554
e454e: mov      dword ptr [0x292038], ebx
e4554: cmp      ebx, dword ptr [0x185574]
e455a: jge      0xe4562
e455c: mov      ebx, dword ptr [0x185574]
e4562: imul     dword ptr [0x185574]
e4568: idiv     ebx
e456a: add      eax, dword ptr [0x185554]
e4570: cmp      eax, dword ptr [0x292024]
e4576: jge      0xe457d
e4578: mov      dword ptr [0x292024], eax
e457d: cmp      eax, dword ptr [0x292028]
e4583: jle      0xe458a
e4585: mov      dword ptr [0x292028], eax
e458a: mov      eax, ecx
e458c: imul     dword ptr [0x185574]
e4592: idiv     ebx
e4594: neg      eax
e4596: add      eax, dword ptr [0x185558]
e459c: cmp      eax, dword ptr [0x29202c]
e45a2: jge      0xe45a9
e45a4: mov      dword ptr [0x29202c], eax
e45a9: cmp      eax, dword ptr [0x292030]
e45af: jle      0xe45b6
e45b1: mov      dword ptr [0x292030], eax
e45b6: mov      eax, dword ptr [edi + 4]
e45b9: mov      ebx, dword ptr [edi + 0xc]
e45bc: mov      ecx, dword ptr [edi + 0x18]
e45bf: mov      dword ptr [esp], eax
e45c2: mov      dword ptr [esp + 4], ebx
e45c6: mov      dword ptr [esp + 8], ecx
e45ca: mov      esi, esp
e45cc: mov      ebx, dword ptr [0x184584]
e45d2: call     0xe208a
e45d7: add      eax, dword ptr [0x184588]
e45dd: add      ebx, dword ptr [0x18458c]
e45e3: add      ecx, dword ptr [0x184590]
e45e9: cmp      ebx, dword ptr [0x292034]
e45ef: jge      0xe45f7
e45f1: mov      dword ptr [0x292034], ebx
e45f7: cmp      ebx, dword ptr [0x292038]
e45fd: jle      0xe4605
e45ff: mov      dword ptr [0x292038], ebx
e4605: cmp      ebx, dword ptr [0x185574]
e460b: jge      0xe4613
e460d: mov      ebx, dword ptr [0x185574]
e4613: imul     dword ptr [0x185574]
e4619: idiv     ebx
e461b: add      eax, dword ptr [0x185554]
e4621: cmp      eax, dword ptr [0x292024]
e4627: jge      0xe462e
e4629: mov      dword ptr [0x292024], eax
e462e: cmp      eax, dword ptr [0x292028]
e4634: jle      0xe463b
e4636: mov      dword ptr [0x292028], eax
e463b: mov      eax, ecx
e463d: imul     dword ptr [0x185574]
e4643: idiv     ebx
e4645: neg      eax
e4647: add      eax, dword ptr [0x185558]
e464d: cmp      eax, dword ptr [0x29202c]
e4653: jge      0xe465a
e4655: mov      dword ptr [0x29202c], eax
e465a: cmp      eax, dword ptr [0x292030]
e4660: jle      0xe4667
e4662: mov      dword ptr [0x292030], eax
e4667: mov      eax, dword ptr [edi + 8]
e466a: mov      ebx, dword ptr [edi + 0xc]
e466d: mov      ecx, dword ptr [edi + 0x18]
e4670: mov      dword ptr [esp], eax
e4673: mov      dword ptr [esp + 4], ebx
e4677: mov      dword ptr [esp + 8], ecx
e467b: mov      esi, esp
e467d: mov      ebx, dword ptr [0x184584]
e4683: call     0xe208a
e4688: add      eax, dword ptr [0x184588]
e468e: add      ebx, dword ptr [0x18458c]
e4694: add      ecx, dword ptr [0x184590]
e469a: cmp      ebx, dword ptr [0x292034]
e46a0: jge      0xe46a8
e46a2: mov      dword ptr [0x292034], ebx
e46a8: cmp      ebx, dword ptr [0x292038]
e46ae: jle      0xe46b6
e46b0: mov      dword ptr [0x292038], ebx
e46b6: cmp      ebx, dword ptr [0x185574]
e46bc: jge      0xe46c4
e46be: mov      ebx, dword ptr [0x185574]
e46c4: imul     dword ptr [0x185574]
e46ca: idiv     ebx
e46cc: add      eax, dword ptr [0x185554]
e46d2: cmp      eax, dword ptr [0x292024]
e46d8: jge      0xe46df
e46da: mov      dword ptr [0x292024], eax
e46df: cmp      eax, dword ptr [0x292028]
e46e5: jle      0xe46ec
e46e7: mov      dword ptr [0x292028], eax
e46ec: mov      eax, ecx
e46ee: imul     dword ptr [0x185574]
e46f4: idiv     ebx
e46f6: neg      eax
e46f8: add      eax, dword ptr [0x185558]
e46fe: cmp      eax, dword ptr [0x29202c]
e4704: jge      0xe470b
e4706: mov      dword ptr [0x29202c], eax
e470b: cmp      eax, dword ptr [0x292030]
e4711: jle      0xe4718
e4713: mov      dword ptr [0x292030], eax
e4718: mov      eax, dword ptr [edi + 4]
e471b: mov      ebx, dword ptr [edi + 0x10]
e471e: mov      ecx, dword ptr [edi + 0x18]
e4721: mov      dword ptr [esp], eax
e4724: mov      dword ptr [esp + 4], ebx
e4728: mov      dword ptr [esp + 8], ecx
e472c: mov      esi, esp
e472e: mov      ebx, dword ptr [0x184584]
e4734: call     0xe208a
e4739: add      eax, dword ptr [0x184588]
e473f: add      ebx, dword ptr [0x18458c]
e4745: add      ecx, dword ptr [0x184590]
e474b: cmp      ebx, dword ptr [0x292034]
e4751: jge      0xe4759
e4753: mov      dword ptr [0x292034], ebx
e4759: cmp      ebx, dword ptr [0x292038]
e475f: jle      0xe4767
e4761: mov      dword ptr [0x292038], ebx
e4767: cmp      ebx, dword ptr [0x185574]
e476d: jge      0xe4775
e476f: mov      ebx, dword ptr [0x185574]
e4775: imul     dword ptr [0x185574]
e477b: idiv     ebx
e477d: add      eax, dword ptr [0x185554]
e4783: cmp      eax, dword ptr [0x292024]
e4789: jge      0xe4790
e478b: mov      dword ptr [0x292024], eax
e4790: cmp      eax, dword ptr [0x292028]
e4796: jle      0xe479d
e4798: mov      dword ptr [0x292028], eax
e479d: mov      eax, ecx
e479f: imul     dword ptr [0x185574]
e47a5: idiv     ebx
e47a7: neg      eax
e47a9: add      eax, dword ptr [0x185558]
e47af: cmp      eax, dword ptr [0x29202c]
e47b5: jge      0xe47bc
e47b7: mov      dword ptr [0x29202c], eax
e47bc: cmp      eax, dword ptr [0x292030]
e47c2: jle      0xe47c9
e47c4: mov      dword ptr [0x292030], eax
e47c9: mov      eax, dword ptr [edi + 8]
e47cc: mov      ebx, dword ptr [edi + 0x10]
e47cf: mov      ecx, dword ptr [edi + 0x18]
e47d2: mov      dword ptr [esp], eax
e47d5: mov      dword ptr [esp + 4], ebx
e47d9: mov      dword ptr [esp + 8], ecx
e47dd: mov      esi, esp
e47df: mov      ebx, dword ptr [0x184584]
e47e5: call     0xe208a
e47ea: add      eax, dword ptr [0x184588]
e47f0: add      ebx, dword ptr [0x18458c]
e47f6: add      ecx, dword ptr [0x184590]
e47fc: cmp      ebx, dword ptr [0x292034]
e4802: jge      0xe480a
e4804: mov      dword ptr [0x292034], ebx
e480a: cmp      ebx, dword ptr [0x292038]
e4810: jle      0xe4818
e4812: mov      dword ptr [0x292038], ebx
e4818: cmp      ebx, dword ptr [0x185574]
e481e: jge      0xe4826
e4820: mov      ebx, dword ptr [0x185574]
e4826: imul     dword ptr [0x185574]
e482c: idiv     ebx
e482e: add      eax, dword ptr [0x185554]
e4834: cmp      eax, dword ptr [0x292024]
e483a: jge      0xe4841
e483c: mov      dword ptr [0x292024], eax
e4841: cmp      eax, dword ptr [0x292028]
e4847: jle      0xe484e
e4849: mov      dword ptr [0x292028], eax
e484e: mov      eax, ecx
e4850: imul     dword ptr [0x185574]
e4856: idiv     ebx
e4858: neg      eax
e485a: add      eax, dword ptr [0x185558]
e4860: cmp      eax, dword ptr [0x29202c]
e4866: jge      0xe486d
e4868: mov      dword ptr [0x29202c], eax
e486d: cmp      eax, dword ptr [0x292030]
e4873: jle      0xe487a
e4875: mov      dword ptr [0x292030], eax
e487a: mov      eax, dword ptr [0x292038]
e487f: cmp      eax, dword ptr [0x185574]
e4885: jl       0xe48bb
e4887: mov      eax, dword ptr [0x292024]
e488c: cmp      eax, dword ptr [0x18554c]
e4892: jg       0xe48bb
e4894: mov      ebx, dword ptr [0x29202c]
e489a: cmp      ebx, dword ptr [0x185550]
e48a0: jg       0xe48bb
e48a2: mov      eax, dword ptr [0x292028]
e48a7: test     eax, eax
e48a9: jl       0xe48bb
e48ab: mov      ebx, dword ptr [0x292030]
e48b1: test     ebx, ebx
e48b3: jl       0xe48bb
e48b5: add      esp, 0xc
e48b8: sub      eax, eax
e48ba: ret      
e48bb: add      esp, 0xc
e48be: or       eax, 0xffffffff
e48c1: ret      
e48c2: add      byte ptr [eax], al
e48c4: add      byte ptr [eax], al
e48c6: add      byte ptr [eax], al
e48c8: add      byte ptr [eax], al
e48ca: add      byte ptr [eax], al
e48cc: add      byte ptr [eax], al
e48ce: add      byte ptr [eax], al
e48d0: mov      dword ptr [0x1847c4], 0
e48da: ret      
e48db: mov      dword ptr [0x1847c4], 6
e48e5: ret      
e48e6: ret      
e48e7: ret      
e48e8: ret      
e48e9: ret      
e48ea: ret      
e48eb: ret      
e48ec: mov      ax, word ptr [edx - 2]
e48f0: mov      dword ptr [0x2dbc04], eax
e48f5: sub      ecx, ecx
e48f7: mov      cx, word ptr [edx]
e48fa: add      edx, 2
e48fd: mov      edi, 0x2d1178
e4902: mov      ebp, ecx
e4904: mov      ebx, dword ptr [0x184564]
e490a: add      bx, word ptr [edx]
e490d: add      edx, 2
e4910: add      ebx, ebx
e4912: lea      esi, [ebx*4 + 0x265f48]
e4919: movsd    dword ptr es:[edi], dword ptr [esi]
e491a: movsd    dword ptr es:[edi], dword ptr [esi]
e491b: mov      esi, dword ptr [ebx*8 + 0x267e90]
e4922: mov      dword ptr [edi + 4], esi
e4925: mov      esi, dword ptr [ebx*8 + 0x267e98]
e492c: mov      dword ptr [edi + 0xc], esi
e492f: add      edi, 0x1c
e4932: dec      ebp
e4933: jne      0xe4904
e4935: mov      eax, ecx
e4937: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e493e: mov      edi, dword ptr [0x2925ec]
e4944: cmp      edi, 0x2d0df0
e494a: jge      0xe498a
e494c: mov      edx, esi
e494e: mov      ebp, eax
e4950: mov      esi, dword ptr [edx]
e4952: add      edx, 4
e4955: mov      ecx, 9
e495a: rep movsd dword ptr es:[edi], dword ptr [esi]
e495c: dec      ebp
e495d: jne      0xe4950
e495f: mov      dword ptr [edi], eax
e4961: mov      edx, dword ptr [0x2dbc04]
e4967: mov      dword ptr [edi + 4], edx
e496a: mov      dword ptr [edi + 8], 0xffffffff
e4971: mov      eax, dword ptr [0x2dbc10]
e4976: mov      dword ptr [edi + 0xc], eax
e4979: mov      eax, dword ptr [0x1847c4]
e497e: mov      dword ptr [edi + 0x10], eax
e4981: add      edi, 0x24
e4984: mov      dword ptr [0x2925ec], edi
e498a: ret      
e498b: mov      ax, word ptr [edx - 2]
e498f: mov      dword ptr [0x2dbc04], eax
e4994: sub      ecx, ecx
e4996: mov      cx, word ptr [edx]
e4999: add      edx, 2
e499c: mov      edi, 0x2d1178
e49a1: mov      ebp, ecx
e49a3: mov      ebx, dword ptr [0x184564]
e49a9: add      bx, word ptr [edx]
e49ac: add      edx, 2
e49af: add      ebx, ebx
e49b1: lea      esi, [ebx*4 + 0x265f48]
e49b8: movsd    dword ptr es:[edi], dword ptr [esi]
e49b9: movsd    dword ptr es:[edi], dword ptr [esi]
e49ba: mov      esi, dword ptr [ebx*8 + 0x267e90]
e49c1: mov      dword ptr [edi + 4], esi
e49c4: mov      esi, dword ptr [ebx*8 + 0x267e98]
e49cb: mov      dword ptr [edi + 0xc], esi
e49ce: add      edi, 0x1c
e49d1: dec      ebp
e49d2: jne      0xe49a3
e49d4: mov      eax, ecx
e49d6: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e49dd: call     0xe8c21
e49e2: jle      0xe4a30
e49e4: mov      edi, dword ptr [0x2925ec]
e49ea: cmp      edi, 0x2d0df0
e49f0: jge      0xe4a30
e49f2: mov      edx, esi
e49f4: mov      ebp, eax
e49f6: mov      esi, dword ptr [edx]
e49f8: add      edx, 4
e49fb: mov      ecx, 9
e4a00: rep movsd dword ptr es:[edi], dword ptr [esi]
e4a02: dec      ebp
e4a03: jne      0xe49f6
e4a05: mov      dword ptr [edi], eax
e4a07: mov      edx, dword ptr [0x2dbc04]
e4a0d: mov      dword ptr [edi + 4], edx
e4a10: mov      dword ptr [edi + 8], 0xffffffff
e4a17: mov      eax, dword ptr [0x2dbc10]
e4a1c: mov      dword ptr [edi + 0xc], eax
e4a1f: mov      eax, dword ptr [0x1847c4]
e4a24: mov      dword ptr [edi + 0x10], eax
e4a27: add      edi, 0x24
e4a2a: mov      dword ptr [0x2925ec], edi
e4a30: ret      
e4a31: mov      ax, word ptr [edx - 2]
e4a35: mov      dword ptr [0x2dbc04], eax
e4a3a: sub      ecx, ecx
e4a3c: mov      cx, word ptr [edx]
e4a3f: add      edx, 2
e4a42: mov      edi, 0x2d1178
e4a47: mov      ebp, ecx
e4a49: mov      ebx, dword ptr [0x184564]
e4a4f: add      bx, word ptr [edx]
e4a52: add      ebx, ebx
e4a54: add      edx, 2
e4a57: lea      esi, [ebx*4 + 0x265f48]
e4a5e: movsd    dword ptr es:[edi], dword ptr [esi]
e4a5f: movsd    dword ptr es:[edi], dword ptr [esi]
e4a60: lea      esi, [ebx*8 + 0x267e8c]
e4a67: movsd    dword ptr es:[edi], dword ptr [esi]
e4a68: movsd    dword ptr es:[edi], dword ptr [esi]
e4a69: movsd    dword ptr es:[edi], dword ptr [esi]
e4a6a: movsd    dword ptr es:[edi], dword ptr [esi]
e4a6b: add      edi, 0xc
e4a6e: dec      ebp
e4a6f: jne      0xe4a49
e4a71: mov      eax, ecx
e4a73: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4a7a: call     0xe87e0
e4a7f: jle      0xe4acd
e4a81: mov      edi, dword ptr [0x2925ec]
e4a87: cmp      edi, 0x2d0df0
e4a8d: jge      0xe4acd
e4a8f: mov      edx, esi
e4a91: mov      ebp, eax
e4a93: mov      esi, dword ptr [edx]
e4a95: add      edx, 4
e4a98: mov      ecx, 9
e4a9d: rep movsd dword ptr es:[edi], dword ptr [esi]
e4a9f: dec      ebp
e4aa0: jne      0xe4a93
e4aa2: mov      dword ptr [edi], eax
e4aa4: mov      edx, dword ptr [0x2dbc04]
e4aaa: mov      dword ptr [edi + 4], edx
e4aad: mov      dword ptr [edi + 8], 0xffffffff
e4ab4: mov      eax, dword ptr [0x2dbc10]
e4ab9: mov      dword ptr [edi + 0xc], eax
e4abc: mov      eax, dword ptr [0x1847c4]
e4ac1: mov      dword ptr [edi + 0x10], eax
e4ac4: add      edi, 0x24
e4ac7: mov      dword ptr [0x2925ec], edi
e4acd: ret      
e4ace: mov      ax, word ptr [edx - 2]
e4ad2: mov      dword ptr [0x2dbc04], eax
e4ad7: sub      ecx, ecx
e4ad9: mov      cx, word ptr [edx]
e4adc: add      edx, 2
e4adf: mov      edi, 0x2d1178
e4ae4: mov      ebp, ecx
e4ae6: mov      ebx, dword ptr [0x184564]
e4aec: add      bx, word ptr [edx]
e4aef: add      ebx, ebx
e4af1: add      edx, 2
e4af4: lea      esi, [ebx*4 + 0x265f48]
e4afb: movsd    dword ptr es:[edi], dword ptr [esi]
e4afc: movsd    dword ptr es:[edi], dword ptr [esi]
e4afd: lea      esi, [ebx*8 + 0x267e8c]
e4b04: movsd    dword ptr es:[edi], dword ptr [esi]
e4b05: movsd    dword ptr es:[edi], dword ptr [esi]
e4b06: movsd    dword ptr es:[edi], dword ptr [esi]
e4b07: movsd    dword ptr es:[edi], dword ptr [esi]
e4b08: add      edi, 0xc
e4b0b: dec      ebp
e4b0c: jne      0xe4ae6
e4b0e: mov      eax, ecx
e4b10: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4b17: call     0xe87e0
e4b1c: jle      0xe4b71
e4b1e: call     0xe8c21
e4b23: jle      0xe4b71
e4b25: mov      edi, dword ptr [0x2925ec]
e4b2b: cmp      edi, 0x2d0df0
e4b31: jge      0xe4b71
e4b33: mov      edx, esi
e4b35: mov      ebp, eax
e4b37: mov      esi, dword ptr [edx]
e4b39: add      edx, 4
e4b3c: mov      ecx, 9
e4b41: rep movsd dword ptr es:[edi], dword ptr [esi]
e4b43: dec      ebp
e4b44: jne      0xe4b37
e4b46: mov      dword ptr [edi], eax
e4b48: mov      edx, dword ptr [0x2dbc04]
e4b4e: mov      dword ptr [edi + 4], edx
e4b51: mov      dword ptr [edi + 8], 0xffffffff
e4b58: mov      eax, dword ptr [0x2dbc10]
e4b5d: mov      dword ptr [edi + 0xc], eax
e4b60: mov      eax, dword ptr [0x1847c4]
e4b65: mov      dword ptr [edi + 0x10], eax
e4b68: add      edi, 0x24
e4b6b: mov      dword ptr [0x2925ec], edi
e4b71: ret      
e4b72: mov      ax, word ptr [edx - 2]
e4b76: mov      dword ptr [0x2dbc04], eax
e4b7b: sub      ecx, ecx
e4b7d: mov      cx, word ptr [edx]
e4b80: add      edx, 2
e4b83: mov      edi, 0x2d1178
e4b88: mov      ebp, ecx
e4b8a: mov      ebx, dword ptr [0x184564]
e4b90: add      bx, word ptr [edx]
e4b93: add      edx, 2
e4b96: add      ebx, ebx
e4b98: lea      esi, [ebx*4 + 0x265f48]
e4b9f: movsd    dword ptr es:[edi], dword ptr [esi]
e4ba0: movsd    dword ptr es:[edi], dword ptr [esi]
e4ba1: mov      esi, dword ptr [ebx*8 + 0x267e90]
e4ba8: mov      dword ptr [edi + 4], esi
e4bab: mov      esi, dword ptr [ebx*8 + 0x267e98]
e4bb2: mov      dword ptr [edi + 0xc], esi
e4bb5: add      edi, 0x1c
e4bb8: dec      ebp
e4bb9: jne      0xe4b8a
e4bbb: mov      edi, 0x2d1178
e4bc0: mov      ebp, ecx
e4bc2: fild     word ptr [edx]
e4bc4: add      edx, 2
e4bc7: fstp     dword ptr [edi + 0x18]
e4bca: add      edi, 0x24
e4bcd: dec      ebp
e4bce: jne      0xe4bc2
e4bd0: sub      eax, eax
e4bd2: mov      ax, word ptr [edx]
e4bd5: mov      eax, dword ptr [eax*4 + 0x2d1c04]
e4bdc: mov      dword ptr [0x2dbc10], eax
e4be1: mov      eax, ecx
e4be3: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4bea: mov      edi, dword ptr [0x2925ec]
e4bf0: cmp      edi, 0x2d0df0
e4bf6: jge      0xe4c35
e4bf8: mov      edx, esi
e4bfa: mov      ebp, eax
e4bfc: mov      esi, dword ptr [edx]
e4bfe: add      edx, 4
e4c01: mov      ecx, 9
e4c06: rep movsd dword ptr es:[edi], dword ptr [esi]
e4c08: dec      ebp
e4c09: jne      0xe4bfc
e4c0b: mov      dword ptr [edi], eax
e4c0d: mov      edx, dword ptr [0x2dbc04]
e4c13: mov      dword ptr [edi + 4], edx
e4c16: mov      dword ptr [edi + 8], 0xffffffff
e4c1d: mov      eax, dword ptr [0x2dbc10]
e4c22: mov      dword ptr [edi + 0xc], eax
e4c25: mov      dword ptr [edi + 0x10], 5
e4c2c: add      edi, 0x24
e4c2f: mov      dword ptr [0x2925ec], edi
e4c35: ret      
e4c36: mov      ax, word ptr [edx - 2]
e4c3a: mov      dword ptr [0x2dbc04], eax
e4c3f: sub      ecx, ecx
e4c41: mov      cx, word ptr [edx]
e4c44: add      edx, 2
e4c47: mov      edi, 0x2d1178
e4c4c: mov      ebp, ecx
e4c4e: mov      ebx, dword ptr [0x184564]
e4c54: add      bx, word ptr [edx]
e4c57: add      edx, 2
e4c5a: add      ebx, ebx
e4c5c: lea      esi, [ebx*4 + 0x265f48]
e4c63: movsd    dword ptr es:[edi], dword ptr [esi]
e4c64: movsd    dword ptr es:[edi], dword ptr [esi]
e4c65: mov      esi, dword ptr [ebx*8 + 0x267e90]
e4c6c: mov      dword ptr [edi + 4], esi
e4c6f: mov      esi, dword ptr [ebx*8 + 0x267e98]
e4c76: mov      dword ptr [edi + 0xc], esi
e4c79: add      edi, 0x1c
e4c7c: dec      ebp
e4c7d: jne      0xe4c4e
e4c7f: mov      edi, 0x2d1178
e4c84: mov      ebp, ecx
e4c86: fild     word ptr [edx]
e4c88: add      edx, 2
e4c8b: fstp     dword ptr [edi + 0x18]
e4c8e: add      edi, 0x24
e4c91: dec      ebp
e4c92: jne      0xe4c86
e4c94: sub      eax, eax
e4c96: mov      ax, word ptr [edx]
e4c99: mov      eax, dword ptr [eax*4 + 0x2d1c04]
e4ca0: mov      dword ptr [0x2dbc10], eax
e4ca5: mov      eax, ecx
e4ca7: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4cae: call     0xe8e7f
e4cb3: jle      0xe4d00
e4cb5: mov      edi, dword ptr [0x2925ec]
e4cbb: cmp      edi, 0x2d0df0
e4cc1: jge      0xe4d00
e4cc3: mov      edx, esi
e4cc5: mov      ebp, eax
e4cc7: mov      esi, dword ptr [edx]
e4cc9: add      edx, 4
e4ccc: mov      ecx, 9
e4cd1: rep movsd dword ptr es:[edi], dword ptr [esi]
e4cd3: dec      ebp
e4cd4: jne      0xe4cc7
e4cd6: mov      dword ptr [edi], eax
e4cd8: mov      edx, dword ptr [0x2dbc04]
e4cde: mov      dword ptr [edi + 4], edx
e4ce1: mov      dword ptr [edi + 8], 0xffffffff
e4ce8: mov      eax, dword ptr [0x2dbc10]
e4ced: mov      dword ptr [edi + 0xc], eax
e4cf0: mov      dword ptr [edi + 0x10], 5
e4cf7: add      edi, 0x24
e4cfa: mov      dword ptr [0x2925ec], edi
e4d00: ret      
e4d01: mov      ax, word ptr [edx - 2]
e4d05: mov      dword ptr [0x2dbc04], eax
e4d0a: sub      ecx, ecx
e4d0c: mov      cx, word ptr [edx]
e4d0f: add      edx, 2
e4d12: mov      edi, 0x2d1178
e4d17: mov      ebp, ecx
e4d19: mov      ebx, dword ptr [0x184564]
e4d1f: add      bx, word ptr [edx]
e4d22: add      ebx, ebx
e4d24: add      edx, 2
e4d27: lea      esi, [ebx*4 + 0x265f48]
e4d2e: movsd    dword ptr es:[edi], dword ptr [esi]
e4d2f: movsd    dword ptr es:[edi], dword ptr [esi]
e4d30: lea      esi, [ebx*8 + 0x267e8c]
e4d37: movsd    dword ptr es:[edi], dword ptr [esi]
e4d38: movsd    dword ptr es:[edi], dword ptr [esi]
e4d39: movsd    dword ptr es:[edi], dword ptr [esi]
e4d3a: movsd    dword ptr es:[edi], dword ptr [esi]
e4d3b: add      edi, 0xc
e4d3e: dec      ebp
e4d3f: jne      0xe4d19
e4d41: mov      edi, 0x2d1178
e4d46: mov      ebp, ecx
e4d48: fild     word ptr [edx]
e4d4a: add      edx, 2
e4d4d: fstp     dword ptr [edi + 0x18]
e4d50: add      edi, 0x24
e4d53: dec      ebp
e4d54: jne      0xe4d48
e4d56: sub      eax, eax
e4d58: mov      ax, word ptr [edx]
e4d5b: mov      eax, dword ptr [eax*4 + 0x2d1c04]
e4d62: mov      dword ptr [0x2dbc10], eax
e4d67: mov      eax, ecx
e4d69: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4d70: call     0xe893d
e4d75: jle      0xe4dc2
e4d77: mov      edi, dword ptr [0x2925ec]
e4d7d: cmp      edi, 0x2d0df0
e4d83: jge      0xe4dc2
e4d85: mov      edx, esi
e4d87: mov      ebp, eax
e4d89: mov      esi, dword ptr [edx]
e4d8b: add      edx, 4
e4d8e: mov      ecx, 9
e4d93: rep movsd dword ptr es:[edi], dword ptr [esi]
e4d95: dec      ebp
e4d96: jne      0xe4d89
e4d98: mov      dword ptr [edi], eax
e4d9a: mov      edx, dword ptr [0x2dbc04]
e4da0: mov      dword ptr [edi + 4], edx
e4da3: mov      dword ptr [edi + 8], 0xffffffff
e4daa: mov      eax, dword ptr [0x2dbc10]
e4daf: mov      dword ptr [edi + 0xc], eax
e4db2: mov      dword ptr [edi + 0x10], 5
e4db9: add      edi, 0x24
e4dbc: mov      dword ptr [0x2925ec], edi
e4dc2: ret      
e4dc3: mov      ax, word ptr [edx - 2]
e4dc7: mov      dword ptr [0x2dbc04], eax
e4dcc: sub      ecx, ecx
e4dce: mov      cx, word ptr [edx]
e4dd1: add      edx, 2
e4dd4: mov      edi, 0x2d1178
e4dd9: mov      ebp, ecx
e4ddb: mov      ebx, dword ptr [0x184564]
e4de1: add      bx, word ptr [edx]
e4de4: add      ebx, ebx
e4de6: add      edx, 2
e4de9: lea      esi, [ebx*4 + 0x265f48]
e4df0: movsd    dword ptr es:[edi], dword ptr [esi]
e4df1: movsd    dword ptr es:[edi], dword ptr [esi]
e4df2: lea      esi, [ebx*8 + 0x267e8c]
e4df9: movsd    dword ptr es:[edi], dword ptr [esi]
e4dfa: movsd    dword ptr es:[edi], dword ptr [esi]
e4dfb: movsd    dword ptr es:[edi], dword ptr [esi]
e4dfc: movsd    dword ptr es:[edi], dword ptr [esi]
e4dfd: add      edi, 0xc
e4e00: dec      ebp
e4e01: jne      0xe4ddb
e4e03: mov      edi, 0x2d1178
e4e08: mov      ebp, ecx
e4e0a: fild     word ptr [edx]
e4e0c: add      edx, 2
e4e0f: fstp     dword ptr [edi + 0x18]
e4e12: add      edi, 0x24
e4e15: dec      ebp
e4e16: jne      0xe4e0a
e4e18: sub      eax, eax
e4e1a: mov      ax, word ptr [edx]
e4e1d: mov      eax, dword ptr [eax*4 + 0x2d1c04]
e4e24: mov      dword ptr [0x2dbc10], eax
e4e29: mov      eax, ecx
e4e2b: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4e32: call     0xe893d
e4e37: jle      0xe4e8b
e4e39: call     0xe8e7f
e4e3e: jle      0xe4e8b
e4e40: mov      edi, dword ptr [0x2925ec]
e4e46: cmp      edi, 0x2d0df0
e4e4c: jge      0xe4e8b
e4e4e: mov      edx, esi
e4e50: mov      ebp, eax
e4e52: mov      esi, dword ptr [edx]
e4e54: add      edx, 4
e4e57: mov      ecx, 9
e4e5c: rep movsd dword ptr es:[edi], dword ptr [esi]
e4e5e: dec      ebp
e4e5f: jne      0xe4e52
e4e61: mov      dword ptr [edi], eax
e4e63: mov      edx, dword ptr [0x2dbc04]
e4e69: mov      dword ptr [edi + 4], edx
e4e6c: mov      dword ptr [edi + 8], 0xffffffff
e4e73: mov      eax, dword ptr [0x2dbc10]
e4e78: mov      dword ptr [edi + 0xc], eax
e4e7b: mov      dword ptr [edi + 0x10], 5
e4e82: add      edi, 0x24
e4e85: mov      dword ptr [0x2925ec], edi
e4e8b: ret      
e4e8c: mov      ax, word ptr [edx - 2]
e4e90: mov      dword ptr [0x2dbc04], eax
e4e95: sub      ecx, ecx
e4e97: mov      cx, word ptr [edx]
e4e9a: add      edx, 2
e4e9d: mov      edi, 0x2d1178
e4ea2: mov      ebp, ecx
e4ea4: mov      ebx, dword ptr [0x184564]
e4eaa: add      bx, word ptr [edx]
e4ead: add      edx, 2
e4eb0: add      ebx, ebx
e4eb2: lea      esi, [ebx*4 + 0x265f48]
e4eb9: movsd    dword ptr es:[edi], dword ptr [esi]
e4eba: movsd    dword ptr es:[edi], dword ptr [esi]
e4ebb: mov      esi, dword ptr [ebx*8 + 0x267e90]
e4ec2: mov      dword ptr [edi + 4], esi
e4ec5: mov      esi, dword ptr [ebx*8 + 0x267e98]
e4ecc: mov      dword ptr [edi + 0xc], esi
e4ecf: add      edi, 0x1c
e4ed2: dec      ebp
e4ed3: jne      0xe4ea4
e4ed5: mov      edi, 0x2d1178
e4eda: mov      ebp, ecx
e4edc: mov      esi, edx
e4ede: fild     word ptr [esi]
e4ee0: fstp     dword ptr [edi + 0x18]
e4ee3: fild     word ptr [esi + 2]
e4ee6: fstp     dword ptr [edi + 0x1c]
e4ee9: add      esi, 4
e4eec: add      edi, 0x24
e4eef: dec      ebp
e4ef0: jne      0xe4ede
e4ef2: mov      edx, esi
e4ef4: mov      ebx, dword ptr [edx]
e4ef6: add      edx, 4
e4ef9: mov      dword ptr [0x2d1174], ebx
e4eff: mov      eax, ecx
e4f01: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4f08: jmp      0xe66eb
e4f0d: ret      
e4f0e: mov      ax, word ptr [edx - 2]
e4f12: mov      dword ptr [0x2dbc04], eax
e4f17: sub      ecx, ecx
e4f19: mov      cx, word ptr [edx]
e4f1c: add      edx, 2
e4f1f: mov      edi, 0x2d1178
e4f24: mov      ebp, ecx
e4f26: mov      ebx, dword ptr [0x184564]
e4f2c: add      bx, word ptr [edx]
e4f2f: add      edx, 2
e4f32: add      ebx, ebx
e4f34: lea      esi, [ebx*4 + 0x265f48]
e4f3b: movsd    dword ptr es:[edi], dword ptr [esi]
e4f3c: movsd    dword ptr es:[edi], dword ptr [esi]
e4f3d: mov      esi, dword ptr [ebx*8 + 0x267e90]
e4f44: mov      dword ptr [edi + 4], esi
e4f47: mov      esi, dword ptr [ebx*8 + 0x267e98]
e4f4e: mov      dword ptr [edi + 0xc], esi
e4f51: add      edi, 0x1c
e4f54: dec      ebp
e4f55: jne      0xe4f26
e4f57: mov      edi, 0x2d1178
e4f5c: mov      ebp, ecx
e4f5e: mov      esi, edx
e4f60: fild     word ptr [esi]
e4f62: fstp     dword ptr [edi + 0x18]
e4f65: fild     word ptr [esi + 2]
e4f68: fstp     dword ptr [edi + 0x1c]
e4f6b: add      esi, 4
e4f6e: add      edi, 0x24
e4f71: dec      ebp
e4f72: jne      0xe4f60
e4f74: mov      edx, esi
e4f76: mov      ebx, dword ptr [edx]
e4f78: add      edx, 4
e4f7b: mov      dword ptr [0x2d1174], ebx
e4f81: mov      eax, ecx
e4f83: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e4f8a: call     0xe90f9
e4f8f: jle      0xe4f96
e4f91: jmp      0xe66eb
e4f96: ret      
e4f97: mov      ax, word ptr [edx - 2]
e4f9b: mov      dword ptr [0x2dbc04], eax
e4fa0: sub      ecx, ecx
e4fa2: mov      cx, word ptr [edx]
e4fa5: add      edx, 2
e4fa8: mov      edi, 0x2d1178
e4fad: mov      ebp, ecx
e4faf: mov      ebx, dword ptr [0x184564]
e4fb5: add      bx, word ptr [edx]
e4fb8: add      ebx, ebx
e4fba: add      edx, 2
e4fbd: lea      esi, [ebx*4 + 0x265f48]
e4fc4: movsd    dword ptr es:[edi], dword ptr [esi]
e4fc5: movsd    dword ptr es:[edi], dword ptr [esi]
e4fc6: lea      esi, [ebx*8 + 0x267e8c]
e4fcd: movsd    dword ptr es:[edi], dword ptr [esi]
e4fce: movsd    dword ptr es:[edi], dword ptr [esi]
e4fcf: movsd    dword ptr es:[edi], dword ptr [esi]
e4fd0: movsd    dword ptr es:[edi], dword ptr [esi]
e4fd1: add      edi, 0xc
e4fd4: dec      ebp
e4fd5: jne      0xe4faf
e4fd7: mov      edi, 0x2d1178
e4fdc: mov      ebp, ecx
e4fde: mov      esi, edx
e4fe0: fild     word ptr [esi]
e4fe2: fstp     dword ptr [edi + 0x18]
e4fe5: fild     word ptr [esi + 2]
e4fe8: fstp     dword ptr [edi + 0x1c]
e4feb: add      esi, 4
e4fee: add      edi, 0x24
e4ff1: dec      ebp
e4ff2: jne      0xe4fe0
e4ff4: mov      edx, esi
e4ff6: mov      ebx, dword ptr [edx]
e4ff8: add      edx, 4
e4ffb: mov      dword ptr [0x2d1174], ebx
e5001: mov      eax, ecx
e5003: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e500a: call     0xe8aa8
e500f: jle      0xe5016
e5011: jmp      0xe66eb
e5016: ret      
e5017: mov      ax, word ptr [edx - 2]
e501b: mov      dword ptr [0x2dbc04], eax
e5020: sub      ecx, ecx
e5022: mov      cx, word ptr [edx]
e5025: add      edx, 2
e5028: mov      edi, 0x2d1178
e502d: mov      ebp, ecx
e502f: mov      ebx, dword ptr [0x184564]
e5035: add      bx, word ptr [edx]
e5038: add      ebx, ebx
e503a: add      edx, 2
e503d: lea      esi, [ebx*4 + 0x265f48]
e5044: movsd    dword ptr es:[edi], dword ptr [esi]
e5045: movsd    dword ptr es:[edi], dword ptr [esi]
e5046: lea      esi, [ebx*8 + 0x267e8c]
e504d: movsd    dword ptr es:[edi], dword ptr [esi]
e504e: movsd    dword ptr es:[edi], dword ptr [esi]
e504f: movsd    dword ptr es:[edi], dword ptr [esi]
e5050: movsd    dword ptr es:[edi], dword ptr [esi]
e5051: add      edi, 0xc
e5054: dec      ebp
e5055: jne      0xe502f
e5057: mov      edi, 0x2d1178
e505c: mov      ebp, ecx
e505e: mov      esi, edx
e5060: fild     word ptr [esi]
e5062: fstp     dword ptr [edi + 0x18]
e5065: fild     word ptr [esi + 2]
e5068: fstp     dword ptr [edi + 0x1c]
e506b: add      esi, 4
e506e: add      edi, 0x24
e5071: dec      ebp
e5072: jne      0xe5060
e5074: mov      edx, esi
e5076: mov      ebx, dword ptr [edx]
e5078: add      edx, 4
e507b: mov      dword ptr [0x2d1174], ebx
e5081: mov      eax, ecx
e5083: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e508a: call     0xe8aa8
e508f: jle      0xe509d
e5091: call     0xe90f9
e5096: jle      0xe509d
e5098: jmp      0xe66eb
e509d: ret      
e509e: mov      ax, word ptr [edx - 2]
e50a2: mov      dword ptr [0x2dbc04], eax
e50a7: sub      ecx, ecx
e50a9: mov      cx, word ptr [edx]
e50ac: add      edx, 2
e50af: mov      edi, 0x2d1178
e50b4: mov      ebp, ecx
e50b6: mov      ebx, dword ptr [0x184564]
e50bc: add      bx, word ptr [edx]
e50bf: add      ebx, ebx
e50c1: add      edx, 2
e50c4: lea      esi, [ebx*4 + 0x265f48]
e50cb: movsd    dword ptr es:[edi], dword ptr [esi]
e50cc: movsd    dword ptr es:[edi], dword ptr [esi]
e50cd: lea      esi, [ebx*8 + 0x267e8c]
e50d4: movsd    dword ptr es:[edi], dword ptr [esi]
e50d5: movsd    dword ptr es:[edi], dword ptr [esi]
e50d6: movsd    dword ptr es:[edi], dword ptr [esi]
e50d7: movsd    dword ptr es:[edi], dword ptr [esi]
e50d8: add      edi, 0xc
e50db: dec      ebp
e50dc: jne      0xe50b6
e50de: sub      edx, ecx
e50e0: sub      edx, ecx
e50e2: mov      edi, 0x2d1190
e50e7: mov      ebp, ecx
e50e9: mov      ebx, dword ptr [0x184564]
e50ef: add      bx, word ptr [edx]
e50f2: add      edx, 2
e50f5: mov      eax, dword ptr [ebx*4 + 0x26ebfc]
e50fc: mov      dword ptr [edi], eax
e50fe: add      edi, 0x24
e5101: dec      ebp
e5102: jne      0xe50e9
e5104: mov      ebx, dword ptr [edx]
e5106: add      edx, 4
e5109: mov      dword ptr [0x2d1174], ebx
e510f: mov      eax, ecx
e5111: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5118: call     0xe6508
e511d: ret      
e511e: mov      ax, word ptr [edx - 2]
e5122: mov      dword ptr [0x2dbc04], eax
e5127: sub      ecx, ecx
e5129: mov      cx, word ptr [edx]
e512c: add      edx, 2
e512f: mov      edi, 0x2d1178
e5134: mov      ebp, ecx
e5136: mov      ebx, dword ptr [0x184564]
e513c: add      bx, word ptr [edx]
e513f: add      ebx, ebx
e5141: add      edx, 2
e5144: lea      esi, [ebx*4 + 0x265f48]
e514b: movsd    dword ptr es:[edi], dword ptr [esi]
e514c: movsd    dword ptr es:[edi], dword ptr [esi]
e514d: lea      esi, [ebx*8 + 0x267e8c]
e5154: movsd    dword ptr es:[edi], dword ptr [esi]
e5155: movsd    dword ptr es:[edi], dword ptr [esi]
e5156: movsd    dword ptr es:[edi], dword ptr [esi]
e5157: movsd    dword ptr es:[edi], dword ptr [esi]
e5158: add      edi, 0xc
e515b: dec      ebp
e515c: jne      0xe5136
e515e: sub      edx, ecx
e5160: sub      edx, ecx
e5162: mov      edi, 0x2d1190
e5167: mov      ebp, ecx
e5169: mov      ebx, dword ptr [0x184564]
e516f: add      bx, word ptr [edx]
e5172: add      edx, 2
e5175: mov      eax, dword ptr [ebx*4 + 0x26ebfc]
e517c: mov      dword ptr [edi], eax
e517e: add      edi, 0x24
e5181: dec      ebp
e5182: jne      0xe5169
e5184: mov      ebx, dword ptr [edx]
e5186: add      edx, 4
e5189: mov      dword ptr [0x2d1174], ebx
e518f: mov      eax, ecx
e5191: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5198: call     0xe6508
e519d: call     0xe90f9
e51a2: jle      0xe51a4
e51a4: ret      
e51a5: mov      ax, word ptr [edx - 2]
e51a9: mov      dword ptr [0x2dbc04], eax
e51ae: sub      ecx, ecx
e51b0: mov      cx, word ptr [edx]
e51b3: add      edx, 2
e51b6: mov      edi, 0x2d1178
e51bb: mov      ebp, ecx
e51bd: mov      ebx, dword ptr [0x184564]
e51c3: add      bx, word ptr [edx]
e51c6: add      ebx, ebx
e51c8: add      edx, 2
e51cb: lea      esi, [ebx*4 + 0x265f48]
e51d2: movsd    dword ptr es:[edi], dword ptr [esi]
e51d3: movsd    dword ptr es:[edi], dword ptr [esi]
e51d4: lea      esi, [ebx*8 + 0x267e8c]
e51db: movsd    dword ptr es:[edi], dword ptr [esi]
e51dc: movsd    dword ptr es:[edi], dword ptr [esi]
e51dd: movsd    dword ptr es:[edi], dword ptr [esi]
e51de: movsd    dword ptr es:[edi], dword ptr [esi]
e51df: add      edi, 0xc
e51e2: dec      ebp
e51e3: jne      0xe51bd
e51e5: sub      edx, ecx
e51e7: sub      edx, ecx
e51e9: mov      edi, 0x2d1190
e51ee: mov      ebp, ecx
e51f0: mov      ebx, dword ptr [0x184564]
e51f6: add      bx, word ptr [edx]
e51f9: add      edx, 2
e51fc: mov      eax, dword ptr [ebx*4 + 0x26ebfc]
e5203: mov      dword ptr [edi], eax
e5205: add      edi, 0x24
e5208: dec      ebp
e5209: jne      0xe51f0
e520b: mov      ebx, dword ptr [edx]
e520d: add      edx, 4
e5210: mov      dword ptr [0x2d1174], ebx
e5216: mov      eax, ecx
e5218: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e521f: call     0xe6508
e5224: call     0xe8aa8
e5229: jle      0xe522b
e522b: ret      
e522c: mov      ax, word ptr [edx - 2]
e5230: mov      dword ptr [0x2dbc04], eax
e5235: sub      ecx, ecx
e5237: mov      cx, word ptr [edx]
e523a: add      edx, 2
e523d: mov      edi, 0x2d1178
e5242: mov      ebp, ecx
e5244: mov      ebx, dword ptr [0x184564]
e524a: add      bx, word ptr [edx]
e524d: add      ebx, ebx
e524f: add      edx, 2
e5252: lea      esi, [ebx*4 + 0x265f48]
e5259: movsd    dword ptr es:[edi], dword ptr [esi]
e525a: movsd    dword ptr es:[edi], dword ptr [esi]
e525b: lea      esi, [ebx*8 + 0x267e8c]
e5262: movsd    dword ptr es:[edi], dword ptr [esi]
e5263: movsd    dword ptr es:[edi], dword ptr [esi]
e5264: movsd    dword ptr es:[edi], dword ptr [esi]
e5265: movsd    dword ptr es:[edi], dword ptr [esi]
e5266: add      edi, 0xc
e5269: dec      ebp
e526a: jne      0xe5244
e526c: sub      edx, ecx
e526e: sub      edx, ecx
e5270: mov      edi, 0x2d1190
e5275: mov      ebp, ecx
e5277: mov      ebx, dword ptr [0x184564]
e527d: add      bx, word ptr [edx]
e5280: add      edx, 2
e5283: mov      eax, dword ptr [ebx*4 + 0x26ebfc]
e528a: mov      dword ptr [edi], eax
e528c: add      edi, 0x24
e528f: dec      ebp
e5290: jne      0xe5277
e5292: mov      ebx, dword ptr [edx]
e5294: add      edx, 4
e5297: mov      dword ptr [0x2d1174], ebx
e529d: mov      eax, ecx
e529f: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e52a6: call     0xe6508
e52ab: call     0xe8aa8
e52b0: jle      0xe52b9
e52b2: call     0xe90f9
e52b7: jle      0xe52b9
e52b9: ret      
e52ba: mov      ax, word ptr [edx - 2]
e52be: mov      dword ptr [0x2dbc04], eax
e52c3: sub      ecx, ecx
e52c5: mov      cx, word ptr [edx]
e52c8: add      edx, 2
e52cb: mov      edi, 0x2d1178
e52d0: mov      ebp, ecx
e52d2: mov      ebx, dword ptr [0x184564]
e52d8: add      bx, word ptr [edx]
e52db: add      ebx, ebx
e52dd: add      edx, 2
e52e0: lea      esi, [ebx*4 + 0x265f48]
e52e7: movsd    dword ptr es:[edi], dword ptr [esi]
e52e8: movsd    dword ptr es:[edi], dword ptr [esi]
e52e9: lea      esi, [ebx*8 + 0x267e8c]
e52f0: movsd    dword ptr es:[edi], dword ptr [esi]
e52f1: movsd    dword ptr es:[edi], dword ptr [esi]
e52f2: movsd    dword ptr es:[edi], dword ptr [esi]
e52f3: movsd    dword ptr es:[edi], dword ptr [esi]
e52f4: add      edi, 0xc
e52f7: dec      ebp
e52f8: jne      0xe52d2
e52fa: mov      edi, 0x2d1178
e52ff: mov      ebp, ecx
e5301: mov      esi, edx
e5303: fild     word ptr [esi]
e5305: fstp     dword ptr [edi + 0x18]
e5308: fild     word ptr [esi + 2]
e530b: fstp     dword ptr [edi + 0x1c]
e530e: add      esi, 4
e5311: add      edi, 0x24
e5314: dec      ebp
e5315: jne      0xe5303
e5317: mov      edx, esi
e5319: mov      ebx, dword ptr [edx]
e531b: add      edx, 4
e531e: mov      dword ptr [0x2d1174], ebx
e5324: mov      eax, ecx
e5326: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e532d: mov      edi, esi
e532f: mov      ebx, dword ptr [0x1855c0]
e5335: mov      ecx, eax
e5337: mov      edx, dword ptr [edi]
e5339: add      edi, 4
e533c: cmp      dword ptr [edx + 0xc], ebx
e533f: jl       0xe5349
e5341: dec      ecx
e5342: jne      0xe5337
e5344: jmp      0xe6587
e5349: mov      edi, dword ptr [0x2925ec]
e534f: cmp      edi, 0x2d0df0
e5355: jge      0xe5396
e5357: mov      edx, esi
e5359: mov      ebp, eax
e535b: mov      esi, dword ptr [edx]
e535d: add      edx, 4
e5360: mov      ecx, 9
e5365: rep movsd dword ptr es:[edi], dword ptr [esi]
e5367: dec      ebp
e5368: jne      0xe535b
e536a: mov      dword ptr [edi], eax
e536c: mov      edx, dword ptr [0x2dbc04]
e5372: mov      dword ptr [edi + 4], edx
e5375: mov      edx, dword ptr [0x2d1174]
e537b: mov      dword ptr [edi + 8], edx
e537e: mov      eax, dword ptr [0x2dbc10]
e5383: mov      dword ptr [edi + 0xc], eax
e5386: mov      dword ptr [edi + 0x10], 4
e538d: add      edi, 0x24
e5390: mov      dword ptr [0x2925ec], edi
e5396: ret      
e5397: mov      ax, word ptr [edx - 2]
e539b: mov      dword ptr [0x2dbc04], eax
e53a0: sub      ecx, ecx
e53a2: mov      cx, word ptr [edx]
e53a5: add      edx, 2
e53a8: mov      edi, 0x2d1178
e53ad: mov      ebp, ecx
e53af: mov      ebx, dword ptr [0x184564]
e53b5: add      bx, word ptr [edx]
e53b8: add      ebx, ebx
e53ba: add      edx, 2
e53bd: lea      esi, [ebx*4 + 0x265f48]
e53c4: movsd    dword ptr es:[edi], dword ptr [esi]
e53c5: movsd    dword ptr es:[edi], dword ptr [esi]
e53c6: lea      esi, [ebx*8 + 0x267e8c]
e53cd: movsd    dword ptr es:[edi], dword ptr [esi]
e53ce: movsd    dword ptr es:[edi], dword ptr [esi]
e53cf: movsd    dword ptr es:[edi], dword ptr [esi]
e53d0: movsd    dword ptr es:[edi], dword ptr [esi]
e53d1: add      edi, 0xc
e53d4: dec      ebp
e53d5: jne      0xe53af
e53d7: mov      edi, 0x2d1178
e53dc: mov      ebp, ecx
e53de: mov      esi, edx
e53e0: fild     word ptr [esi]
e53e2: fstp     dword ptr [edi + 0x18]
e53e5: fild     word ptr [esi + 2]
e53e8: fstp     dword ptr [edi + 0x1c]
e53eb: add      esi, 4
e53ee: add      edi, 0x24
e53f1: dec      ebp
e53f2: jne      0xe53e0
e53f4: mov      edx, esi
e53f6: mov      ebx, dword ptr [edx]
e53f8: add      edx, 4
e53fb: mov      dword ptr [0x2d1174], ebx
e5401: mov      eax, ecx
e5403: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e540a: call     0xe90f9
e540f: jle      0xe547a
e5411: mov      edi, esi
e5413: mov      ebx, dword ptr [0x1855c0]
e5419: mov      ecx, eax
e541b: mov      edx, dword ptr [edi]
e541d: add      edi, 4
e5420: cmp      dword ptr [edx + 0xc], ebx
e5423: jl       0xe542d
e5425: dec      ecx
e5426: jne      0xe541b
e5428: jmp      0xe6587
e542d: mov      edi, dword ptr [0x2925ec]
e5433: cmp      edi, 0x2d0df0
e5439: jge      0xe547a
e543b: mov      edx, esi
e543d: mov      ebp, eax
e543f: mov      esi, dword ptr [edx]
e5441: add      edx, 4
e5444: mov      ecx, 9
e5449: rep movsd dword ptr es:[edi], dword ptr [esi]
e544b: dec      ebp
e544c: jne      0xe543f
e544e: mov      dword ptr [edi], eax
e5450: mov      edx, dword ptr [0x2dbc04]
e5456: mov      dword ptr [edi + 4], edx
e5459: mov      edx, dword ptr [0x2d1174]
e545f: mov      dword ptr [edi + 8], edx
e5462: mov      eax, dword ptr [0x2dbc10]
e5467: mov      dword ptr [edi + 0xc], eax
e546a: mov      dword ptr [edi + 0x10], 4
e5471: add      edi, 0x24
e5474: mov      dword ptr [0x2925ec], edi
e547a: ret      
e547b: mov      ax, word ptr [edx - 2]
e547f: mov      dword ptr [0x2dbc04], eax
e5484: sub      ecx, ecx
e5486: mov      cx, word ptr [edx]
e5489: add      edx, 2
e548c: mov      edi, 0x2d1178
e5491: mov      ebp, ecx
e5493: mov      ebx, dword ptr [0x184564]
e5499: add      bx, word ptr [edx]
e549c: add      ebx, ebx
e549e: add      edx, 2
e54a1: lea      esi, [ebx*4 + 0x265f48]
e54a8: movsd    dword ptr es:[edi], dword ptr [esi]
e54a9: movsd    dword ptr es:[edi], dword ptr [esi]
e54aa: lea      esi, [ebx*8 + 0x267e8c]
e54b1: movsd    dword ptr es:[edi], dword ptr [esi]
e54b2: movsd    dword ptr es:[edi], dword ptr [esi]
e54b3: movsd    dword ptr es:[edi], dword ptr [esi]
e54b4: movsd    dword ptr es:[edi], dword ptr [esi]
e54b5: add      edi, 0xc
e54b8: dec      ebp
e54b9: jne      0xe5493
e54bb: mov      edi, 0x2d1178
e54c0: mov      ebp, ecx
e54c2: mov      esi, edx
e54c4: fild     word ptr [esi]
e54c6: fstp     dword ptr [edi + 0x18]
e54c9: fild     word ptr [esi + 2]
e54cc: fstp     dword ptr [edi + 0x1c]
e54cf: add      esi, 4
e54d2: add      edi, 0x24
e54d5: dec      ebp
e54d6: jne      0xe54c4
e54d8: mov      edx, esi
e54da: mov      ebx, dword ptr [edx]
e54dc: add      edx, 4
e54df: mov      dword ptr [0x2d1174], ebx
e54e5: mov      eax, ecx
e54e7: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e54ee: call     0xe8aa8
e54f3: jle      0xe555e
e54f5: mov      edi, esi
e54f7: mov      ebx, dword ptr [0x1855c0]
e54fd: mov      ecx, eax
e54ff: mov      edx, dword ptr [edi]
e5501: add      edi, 4
e5504: cmp      dword ptr [edx + 0xc], ebx
e5507: jl       0xe5511
e5509: dec      ecx
e550a: jne      0xe54ff
e550c: jmp      0xe6587
e5511: mov      edi, dword ptr [0x2925ec]
e5517: cmp      edi, 0x2d0df0
e551d: jge      0xe555e
e551f: mov      edx, esi
e5521: mov      ebp, eax
e5523: mov      esi, dword ptr [edx]
e5525: add      edx, 4
e5528: mov      ecx, 9
e552d: rep movsd dword ptr es:[edi], dword ptr [esi]
e552f: dec      ebp
e5530: jne      0xe5523
e5532: mov      dword ptr [edi], eax
e5534: mov      edx, dword ptr [0x2dbc04]
e553a: mov      dword ptr [edi + 4], edx
e553d: mov      edx, dword ptr [0x2d1174]
e5543: mov      dword ptr [edi + 8], edx
e5546: mov      eax, dword ptr [0x2dbc10]
e554b: mov      dword ptr [edi + 0xc], eax
e554e: mov      dword ptr [edi + 0x10], 4
e5555: add      edi, 0x24
e5558: mov      dword ptr [0x2925ec], edi
e555e: ret      
e555f: mov      ax, word ptr [edx - 2]
e5563: mov      dword ptr [0x2dbc04], eax
e5568: sub      ecx, ecx
e556a: mov      cx, word ptr [edx]
e556d: add      edx, 2
e5570: mov      edi, 0x2d1178
e5575: mov      ebp, ecx
e5577: mov      ebx, dword ptr [0x184564]
e557d: add      bx, word ptr [edx]
e5580: add      ebx, ebx
e5582: add      edx, 2
e5585: lea      esi, [ebx*4 + 0x265f48]
e558c: movsd    dword ptr es:[edi], dword ptr [esi]
e558d: movsd    dword ptr es:[edi], dword ptr [esi]
e558e: lea      esi, [ebx*8 + 0x267e8c]
e5595: movsd    dword ptr es:[edi], dword ptr [esi]
e5596: movsd    dword ptr es:[edi], dword ptr [esi]
e5597: movsd    dword ptr es:[edi], dword ptr [esi]
e5598: movsd    dword ptr es:[edi], dword ptr [esi]
e5599: add      edi, 0xc
e559c: dec      ebp
e559d: jne      0xe5577
e559f: mov      edi, 0x2d1178
e55a4: mov      ebp, ecx
e55a6: mov      esi, edx
e55a8: fild     word ptr [esi]
e55aa: fstp     dword ptr [edi + 0x18]
e55ad: fild     word ptr [esi + 2]
e55b0: fstp     dword ptr [edi + 0x1c]
e55b3: add      esi, 4
e55b6: add      edi, 0x24
e55b9: dec      ebp
e55ba: jne      0xe55a8
e55bc: mov      edx, esi
e55be: mov      ebx, dword ptr [edx]
e55c0: add      edx, 4
e55c3: mov      dword ptr [0x2d1174], ebx
e55c9: mov      eax, ecx
e55cb: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e55d2: call     0xe8aa8
e55d7: jle      0xe5649
e55d9: call     0xe90f9
e55de: jle      0xe5649
e55e0: mov      edi, esi
e55e2: mov      ebx, dword ptr [0x1855c0]
e55e8: mov      ecx, eax
e55ea: mov      edx, dword ptr [edi]
e55ec: add      edi, 4
e55ef: cmp      dword ptr [edx + 0xc], ebx
e55f2: jl       0xe55fc
e55f4: dec      ecx
e55f5: jne      0xe55ea
e55f7: jmp      0xe6587
e55fc: mov      edi, dword ptr [0x2925ec]
e5602: cmp      edi, 0x2d0df0
e5608: jge      0xe5649
e560a: mov      edx, esi
e560c: mov      ebp, eax
e560e: mov      esi, dword ptr [edx]
e5610: add      edx, 4
e5613: mov      ecx, 9
e5618: rep movsd dword ptr es:[edi], dword ptr [esi]
e561a: dec      ebp
e561b: jne      0xe560e
e561d: mov      dword ptr [edi], eax
e561f: mov      edx, dword ptr [0x2dbc04]
e5625: mov      dword ptr [edi + 4], edx
e5628: mov      edx, dword ptr [0x2d1174]
e562e: mov      dword ptr [edi + 8], edx
e5631: mov      eax, dword ptr [0x2dbc10]
e5636: mov      dword ptr [edi + 0xc], eax
e5639: mov      dword ptr [edi + 0x10], 4
e5640: add      edi, 0x24
e5643: mov      dword ptr [0x2925ec], edi
e5649: ret      
e564a: mov      ax, word ptr [edx - 2]
e564e: mov      dword ptr [0x2dbc04], eax
e5653: sub      ecx, ecx
e5655: mov      cx, word ptr [edx]
e5658: add      edx, 2
e565b: mov      edi, 0x2d1178
e5660: mov      ebp, ecx
e5662: mov      ebx, dword ptr [0x184564]
e5668: add      bx, word ptr [edx]
e566b: add      edx, 2
e566e: add      ebx, ebx
e5670: lea      esi, [ebx*4 + 0x265f48]
e5677: movsd    dword ptr es:[edi], dword ptr [esi]
e5678: movsd    dword ptr es:[edi], dword ptr [esi]
e5679: mov      esi, dword ptr [ebx*8 + 0x267e90]
e5680: mov      dword ptr [edi + 4], esi
e5683: mov      esi, dword ptr [ebx*8 + 0x267e98]
e568a: mov      dword ptr [edi + 0xc], esi
e568d: add      edi, 0x1c
e5690: dec      ebp
e5691: jne      0xe5662
e5693: mov      edi, 0x2d1178
e5698: mov      ebp, ecx
e569a: mov      esi, edx
e569c: fild     word ptr [esi]
e569e: fstp     dword ptr [edi + 0x18]
e56a1: fild     word ptr [esi + 2]
e56a4: fstp     dword ptr [edi + 0x1c]
e56a7: add      esi, 4
e56aa: add      edi, 0x24
e56ad: dec      ebp
e56ae: jne      0xe569c
e56b0: mov      edx, esi
e56b2: mov      ebx, dword ptr [edx]
e56b4: add      edx, 4
e56b7: mov      dword ptr [0x2d1174], ebx
e56bd: mov      eax, ecx
e56bf: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e56c6: mov      edi, dword ptr [0x2925ec]
e56cc: cmp      edi, 0x2d0df0
e56d2: jge      0xe5713
e56d4: mov      edx, esi
e56d6: mov      ebp, eax
e56d8: mov      esi, dword ptr [edx]
e56da: add      edx, 4
e56dd: mov      ecx, 9
e56e2: rep movsd dword ptr es:[edi], dword ptr [esi]
e56e4: dec      ebp
e56e5: jne      0xe56d8
e56e7: mov      dword ptr [edi], eax
e56e9: mov      edx, dword ptr [0x2dbc04]
e56ef: mov      dword ptr [edi + 4], edx
e56f2: mov      edx, dword ptr [0x2d1174]
e56f8: mov      dword ptr [edi + 8], edx
e56fb: mov      eax, dword ptr [0x2dbc10]
e5700: mov      dword ptr [edi + 0xc], eax
e5703: mov      dword ptr [edi + 0x10], 2
e570a: add      edi, 0x24
e570d: mov      dword ptr [0x2925ec], edi
e5713: ret      
e5714: mov      ax, word ptr [edx - 2]
e5718: mov      dword ptr [0x2dbc04], eax
e571d: sub      ecx, ecx
e571f: mov      cx, word ptr [edx]
e5722: add      edx, 2
e5725: mov      edi, 0x2d1178
e572a: mov      ebp, ecx
e572c: mov      ebx, dword ptr [0x184564]
e5732: add      bx, word ptr [edx]
e5735: add      edx, 2
e5738: add      ebx, ebx
e573a: lea      esi, [ebx*4 + 0x265f48]
e5741: movsd    dword ptr es:[edi], dword ptr [esi]
e5742: movsd    dword ptr es:[edi], dword ptr [esi]
e5743: mov      esi, dword ptr [ebx*8 + 0x267e90]
e574a: mov      dword ptr [edi + 4], esi
e574d: mov      esi, dword ptr [ebx*8 + 0x267e98]
e5754: mov      dword ptr [edi + 0xc], esi
e5757: add      edi, 0x1c
e575a: dec      ebp
e575b: jne      0xe572c
e575d: mov      edi, 0x2d1178
e5762: mov      ebp, ecx
e5764: mov      esi, edx
e5766: fild     word ptr [esi]
e5768: fstp     dword ptr [edi + 0x18]
e576b: fild     word ptr [esi + 2]
e576e: fstp     dword ptr [edi + 0x1c]
e5771: add      esi, 4
e5774: add      edi, 0x24
e5777: dec      ebp
e5778: jne      0xe5766
e577a: mov      edx, esi
e577c: mov      ebx, dword ptr [edx]
e577e: add      edx, 4
e5781: mov      dword ptr [0x2d1174], ebx
e5787: mov      eax, ecx
e5789: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5790: call     0xe90f9
e5795: jle      0xe57e4
e5797: mov      edi, dword ptr [0x2925ec]
e579d: cmp      edi, 0x2d0df0
e57a3: jge      0xe57e4
e57a5: mov      edx, esi
e57a7: mov      ebp, eax
e57a9: mov      esi, dword ptr [edx]
e57ab: add      edx, 4
e57ae: mov      ecx, 9
e57b3: rep movsd dword ptr es:[edi], dword ptr [esi]
e57b5: dec      ebp
e57b6: jne      0xe57a9
e57b8: mov      dword ptr [edi], eax
e57ba: mov      edx, dword ptr [0x2dbc04]
e57c0: mov      dword ptr [edi + 4], edx
e57c3: mov      edx, dword ptr [0x2d1174]
e57c9: mov      dword ptr [edi + 8], edx
e57cc: mov      eax, dword ptr [0x2dbc10]
e57d1: mov      dword ptr [edi + 0xc], eax
e57d4: mov      dword ptr [edi + 0x10], 2
e57db: add      edi, 0x24
e57de: mov      dword ptr [0x2925ec], edi
e57e4: ret      
e57e5: mov      ax, word ptr [edx - 2]
e57e9: mov      dword ptr [0x2dbc04], eax
e57ee: sub      ecx, ecx
e57f0: mov      cx, word ptr [edx]
e57f3: add      edx, 2
e57f6: mov      edi, 0x2d1178
e57fb: mov      ebp, ecx
e57fd: mov      ebx, dword ptr [0x184564]
e5803: add      bx, word ptr [edx]
e5806: add      ebx, ebx
e5808: add      edx, 2
e580b: lea      esi, [ebx*4 + 0x265f48]
e5812: movsd    dword ptr es:[edi], dword ptr [esi]
e5813: movsd    dword ptr es:[edi], dword ptr [esi]
e5814: lea      esi, [ebx*8 + 0x267e8c]
e581b: movsd    dword ptr es:[edi], dword ptr [esi]
e581c: movsd    dword ptr es:[edi], dword ptr [esi]
e581d: movsd    dword ptr es:[edi], dword ptr [esi]
e581e: movsd    dword ptr es:[edi], dword ptr [esi]
e581f: add      edi, 0xc
e5822: dec      ebp
e5823: jne      0xe57fd
e5825: mov      edi, 0x2d1178
e582a: mov      ebp, ecx
e582c: mov      esi, edx
e582e: fild     word ptr [esi]
e5830: fstp     dword ptr [edi + 0x18]
e5833: fild     word ptr [esi + 2]
e5836: fstp     dword ptr [edi + 0x1c]
e5839: add      esi, 4
e583c: add      edi, 0x24
e583f: dec      ebp
e5840: jne      0xe582e
e5842: mov      edx, esi
e5844: mov      ebx, dword ptr [edx]
e5846: add      edx, 4
e5849: mov      dword ptr [0x2d1174], ebx
e584f: mov      eax, ecx
e5851: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5858: call     0xe8aa8
e585d: jle      0xe58ac
e585f: mov      edi, dword ptr [0x2925ec]
e5865: cmp      edi, 0x2d0df0
e586b: jge      0xe58ac
e586d: mov      edx, esi
e586f: mov      ebp, eax
e5871: mov      esi, dword ptr [edx]
e5873: add      edx, 4
e5876: mov      ecx, 9
e587b: rep movsd dword ptr es:[edi], dword ptr [esi]
e587d: dec      ebp
e587e: jne      0xe5871
e5880: mov      dword ptr [edi], eax
e5882: mov      edx, dword ptr [0x2dbc04]
e5888: mov      dword ptr [edi + 4], edx
e588b: mov      edx, dword ptr [0x2d1174]
e5891: mov      dword ptr [edi + 8], edx
e5894: mov      eax, dword ptr [0x2dbc10]
e5899: mov      dword ptr [edi + 0xc], eax
e589c: mov      dword ptr [edi + 0x10], 2
e58a3: add      edi, 0x24
e58a6: mov      dword ptr [0x2925ec], edi
e58ac: ret      
e58ad: mov      ax, word ptr [edx - 2]
e58b1: mov      dword ptr [0x2dbc04], eax
e58b6: sub      ecx, ecx
e58b8: mov      cx, word ptr [edx]
e58bb: add      edx, 2
e58be: mov      edi, 0x2d1178
e58c3: mov      ebp, ecx
e58c5: mov      ebx, dword ptr [0x184564]
e58cb: add      bx, word ptr [edx]
e58ce: add      ebx, ebx
e58d0: add      edx, 2
e58d3: lea      esi, [ebx*4 + 0x265f48]
e58da: movsd    dword ptr es:[edi], dword ptr [esi]
e58db: movsd    dword ptr es:[edi], dword ptr [esi]
e58dc: lea      esi, [ebx*8 + 0x267e8c]
e58e3: movsd    dword ptr es:[edi], dword ptr [esi]
e58e4: movsd    dword ptr es:[edi], dword ptr [esi]
e58e5: movsd    dword ptr es:[edi], dword ptr [esi]
e58e6: movsd    dword ptr es:[edi], dword ptr [esi]
e58e7: add      edi, 0xc
e58ea: dec      ebp
e58eb: jne      0xe58c5
e58ed: mov      edi, 0x2d1178
e58f2: mov      ebp, ecx
e58f4: mov      esi, edx
e58f6: fild     word ptr [esi]
e58f8: fstp     dword ptr [edi + 0x18]
e58fb: fild     word ptr [esi + 2]
e58fe: fstp     dword ptr [edi + 0x1c]
e5901: add      esi, 4
e5904: add      edi, 0x24
e5907: dec      ebp
e5908: jne      0xe58f6
e590a: mov      edx, esi
e590c: mov      ebx, dword ptr [edx]
e590e: add      edx, 4
e5911: mov      dword ptr [0x2d1174], ebx
e5917: mov      eax, ecx
e5919: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5920: call     0xe8aa8
e5925: jle      0xe597b
e5927: call     0xe90f9
e592c: jle      0xe597b
e592e: mov      edi, dword ptr [0x2925ec]
e5934: cmp      edi, 0x2d0df0
e593a: jge      0xe597b
e593c: mov      edx, esi
e593e: mov      ebp, eax
e5940: mov      esi, dword ptr [edx]
e5942: add      edx, 4
e5945: mov      ecx, 9
e594a: rep movsd dword ptr es:[edi], dword ptr [esi]
e594c: dec      ebp
e594d: jne      0xe5940
e594f: mov      dword ptr [edi], eax
e5951: mov      edx, dword ptr [0x2dbc04]
e5957: mov      dword ptr [edi + 4], edx
e595a: mov      edx, dword ptr [0x2d1174]
e5960: mov      dword ptr [edi + 8], edx
e5963: mov      eax, dword ptr [0x2dbc10]
e5968: mov      dword ptr [edi + 0xc], eax
e596b: mov      dword ptr [edi + 0x10], 2
e5972: add      edi, 0x24
e5975: mov      dword ptr [0x2925ec], edi
e597b: ret      
e597c: mov      ax, word ptr [edx - 2]
e5980: mov      dword ptr [0x2dbc04], eax
e5985: sub      ecx, ecx
e5987: mov      cx, word ptr [edx]
e598a: add      edx, 2
e598d: mov      edi, 0x2d1178
e5992: mov      ebp, ecx
e5994: mov      ebx, dword ptr [0x184564]
e599a: add      bx, word ptr [edx]
e599d: add      edx, 2
e59a0: add      ebx, ebx
e59a2: lea      esi, [ebx*4 + 0x265f48]
e59a9: movsd    dword ptr es:[edi], dword ptr [esi]
e59aa: movsd    dword ptr es:[edi], dword ptr [esi]
e59ab: mov      esi, dword ptr [ebx*8 + 0x267e90]
e59b2: mov      dword ptr [edi + 4], esi
e59b5: mov      esi, dword ptr [ebx*8 + 0x267e98]
e59bc: mov      dword ptr [edi + 0xc], esi
e59bf: add      edi, 0x1c
e59c2: dec      ebp
e59c3: jne      0xe5994
e59c5: mov      edi, 0x2d1178
e59ca: mov      ebp, ecx
e59cc: mov      esi, edx
e59ce: fild     word ptr [esi]
e59d0: fstp     dword ptr [edi + 0x18]
e59d3: fild     word ptr [esi + 2]
e59d6: fstp     dword ptr [edi + 0x1c]
e59d9: add      esi, 4
e59dc: add      edi, 0x24
e59df: dec      ebp
e59e0: jne      0xe59ce
e59e2: mov      edx, esi
e59e4: mov      ebx, dword ptr [edx]
e59e6: add      edx, 4
e59e9: mov      dword ptr [0x2d1174], ebx
e59ef: mov      eax, ecx
e59f1: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e59f8: mov      edi, dword ptr [0x2925ec]
e59fe: cmp      edi, 0x2d0df0
e5a04: jge      0xe5a45
e5a06: mov      edx, esi
e5a08: mov      ebp, eax
e5a0a: mov      esi, dword ptr [edx]
e5a0c: add      edx, 4
e5a0f: mov      ecx, 9
e5a14: rep movsd dword ptr es:[edi], dword ptr [esi]
e5a16: dec      ebp
e5a17: jne      0xe5a0a
e5a19: mov      dword ptr [edi], eax
e5a1b: mov      edx, dword ptr [0x2dbc04]
e5a21: mov      dword ptr [edi + 4], edx
e5a24: mov      edx, dword ptr [0x2d1174]
e5a2a: mov      dword ptr [edi + 8], edx
e5a2d: mov      eax, dword ptr [0x2dbc10]
e5a32: mov      dword ptr [edi + 0xc], eax
e5a35: mov      dword ptr [edi + 0x10], 3
e5a3c: add      edi, 0x24
e5a3f: mov      dword ptr [0x2925ec], edi
e5a45: ret      
e5a46: mov      ax, word ptr [edx - 2]
e5a4a: mov      dword ptr [0x2dbc04], eax
e5a4f: sub      ecx, ecx
e5a51: mov      cx, word ptr [edx]
e5a54: add      edx, 2
e5a57: mov      edi, 0x2d1178
e5a5c: mov      ebp, ecx
e5a5e: mov      ebx, dword ptr [0x184564]
e5a64: add      bx, word ptr [edx]
e5a67: add      edx, 2
e5a6a: add      ebx, ebx
e5a6c: lea      esi, [ebx*4 + 0x265f48]
e5a73: movsd    dword ptr es:[edi], dword ptr [esi]
e5a74: movsd    dword ptr es:[edi], dword ptr [esi]
e5a75: mov      esi, dword ptr [ebx*8 + 0x267e90]
e5a7c: mov      dword ptr [edi + 4], esi
e5a7f: mov      esi, dword ptr [ebx*8 + 0x267e98]
e5a86: mov      dword ptr [edi + 0xc], esi
e5a89: add      edi, 0x1c
e5a8c: dec      ebp
e5a8d: jne      0xe5a5e
e5a8f: mov      edi, 0x2d1178
e5a94: mov      ebp, ecx
e5a96: mov      esi, edx
e5a98: fild     word ptr [esi]
e5a9a: fstp     dword ptr [edi + 0x18]
e5a9d: fild     word ptr [esi + 2]
e5aa0: fstp     dword ptr [edi + 0x1c]
e5aa3: add      esi, 4
e5aa6: add      edi, 0x24
e5aa9: dec      ebp
e5aaa: jne      0xe5a98
e5aac: mov      edx, esi
e5aae: mov      ebx, dword ptr [edx]
e5ab0: add      edx, 4
e5ab3: mov      dword ptr [0x2d1174], ebx
e5ab9: mov      eax, ecx
e5abb: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5ac2: call     0xe90f9
e5ac7: jle      0xe5b16
e5ac9: mov      edi, dword ptr [0x2925ec]
e5acf: cmp      edi, 0x2d0df0
e5ad5: jge      0xe5b16
e5ad7: mov      edx, esi
e5ad9: mov      ebp, eax
e5adb: mov      esi, dword ptr [edx]
e5add: add      edx, 4
e5ae0: mov      ecx, 9
e5ae5: rep movsd dword ptr es:[edi], dword ptr [esi]
e5ae7: dec      ebp
e5ae8: jne      0xe5adb
e5aea: mov      dword ptr [edi], eax
e5aec: mov      edx, dword ptr [0x2dbc04]
e5af2: mov      dword ptr [edi + 4], edx
e5af5: mov      edx, dword ptr [0x2d1174]
e5afb: mov      dword ptr [edi + 8], edx
e5afe: mov      eax, dword ptr [0x2dbc10]
e5b03: mov      dword ptr [edi + 0xc], eax
e5b06: mov      dword ptr [edi + 0x10], 3
e5b0d: add      edi, 0x24
e5b10: mov      dword ptr [0x2925ec], edi
e5b16: ret      
e5b17: mov      ax, word ptr [edx - 2]
e5b1b: mov      dword ptr [0x2dbc04], eax
e5b20: sub      ecx, ecx
e5b22: mov      cx, word ptr [edx]
e5b25: add      edx, 2
e5b28: mov      edi, 0x2d1178
e5b2d: mov      ebp, ecx
e5b2f: mov      ebx, dword ptr [0x184564]
e5b35: add      bx, word ptr [edx]
e5b38: add      ebx, ebx
e5b3a: add      edx, 2
e5b3d: lea      esi, [ebx*4 + 0x265f48]
e5b44: movsd    dword ptr es:[edi], dword ptr [esi]
e5b45: movsd    dword ptr es:[edi], dword ptr [esi]
e5b46: lea      esi, [ebx*8 + 0x267e8c]
e5b4d: movsd    dword ptr es:[edi], dword ptr [esi]
e5b4e: movsd    dword ptr es:[edi], dword ptr [esi]
e5b4f: movsd    dword ptr es:[edi], dword ptr [esi]
e5b50: movsd    dword ptr es:[edi], dword ptr [esi]
e5b51: add      edi, 0xc
e5b54: dec      ebp
e5b55: jne      0xe5b2f
e5b57: mov      edi, 0x2d1178
e5b5c: mov      ebp, ecx
e5b5e: mov      esi, edx
e5b60: fild     word ptr [esi]
e5b62: fstp     dword ptr [edi + 0x18]
e5b65: fild     word ptr [esi + 2]
e5b68: fstp     dword ptr [edi + 0x1c]
e5b6b: add      esi, 4
e5b6e: add      edi, 0x24
e5b71: dec      ebp
e5b72: jne      0xe5b60
e5b74: mov      edx, esi
e5b76: mov      ebx, dword ptr [edx]
e5b78: add      edx, 4
e5b7b: mov      dword ptr [0x2d1174], ebx
e5b81: mov      eax, ecx
e5b83: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5b8a: call     0xe8aa8
e5b8f: jle      0xe5bde
e5b91: mov      edi, dword ptr [0x2925ec]
e5b97: cmp      edi, 0x2d0df0
e5b9d: jge      0xe5bde
e5b9f: mov      edx, esi
e5ba1: mov      ebp, eax
e5ba3: mov      esi, dword ptr [edx]
e5ba5: add      edx, 4
e5ba8: mov      ecx, 9
e5bad: rep movsd dword ptr es:[edi], dword ptr [esi]
e5baf: dec      ebp
e5bb0: jne      0xe5ba3
e5bb2: mov      dword ptr [edi], eax
e5bb4: mov      edx, dword ptr [0x2dbc04]
e5bba: mov      dword ptr [edi + 4], edx
e5bbd: mov      edx, dword ptr [0x2d1174]
e5bc3: mov      dword ptr [edi + 8], edx
e5bc6: mov      eax, dword ptr [0x2dbc10]
e5bcb: mov      dword ptr [edi + 0xc], eax
e5bce: mov      dword ptr [edi + 0x10], 3
e5bd5: add      edi, 0x24
e5bd8: mov      dword ptr [0x2925ec], edi
e5bde: ret      
e5bdf: mov      ax, word ptr [edx - 2]
e5be3: mov      dword ptr [0x2dbc04], eax
e5be8: sub      ecx, ecx
e5bea: mov      cx, word ptr [edx]
e5bed: add      edx, 2
e5bf0: mov      edi, 0x2d1178
e5bf5: mov      ebp, ecx
e5bf7: mov      ebx, dword ptr [0x184564]
e5bfd: add      bx, word ptr [edx]
e5c00: add      ebx, ebx
e5c02: add      edx, 2
e5c05: lea      esi, [ebx*4 + 0x265f48]
e5c0c: movsd    dword ptr es:[edi], dword ptr [esi]
e5c0d: movsd    dword ptr es:[edi], dword ptr [esi]
e5c0e: lea      esi, [ebx*8 + 0x267e8c]
e5c15: movsd    dword ptr es:[edi], dword ptr [esi]
e5c16: movsd    dword ptr es:[edi], dword ptr [esi]
e5c17: movsd    dword ptr es:[edi], dword ptr [esi]
e5c18: movsd    dword ptr es:[edi], dword ptr [esi]
e5c19: add      edi, 0xc
e5c1c: dec      ebp
e5c1d: jne      0xe5bf7
e5c1f: mov      edi, 0x2d1178
e5c24: mov      ebp, ecx
e5c26: mov      esi, edx
e5c28: fild     word ptr [esi]
e5c2a: fstp     dword ptr [edi + 0x18]
e5c2d: fild     word ptr [esi + 2]
e5c30: fstp     dword ptr [edi + 0x1c]
e5c33: add      esi, 4
e5c36: add      edi, 0x24
e5c39: dec      ebp
e5c3a: jne      0xe5c28
e5c3c: mov      edx, esi
e5c3e: mov      ebx, dword ptr [edx]
e5c40: add      edx, 4
e5c43: mov      dword ptr [0x2d1174], ebx
e5c49: mov      eax, ecx
e5c4b: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5c52: call     0xe8aa8
e5c57: jle      0xe5cad
e5c59: call     0xe90f9
e5c5e: jle      0xe5cad
e5c60: mov      edi, dword ptr [0x2925ec]
e5c66: cmp      edi, 0x2d0df0
e5c6c: jge      0xe5cad
e5c6e: mov      edx, esi
e5c70: mov      ebp, eax
e5c72: mov      esi, dword ptr [edx]
e5c74: add      edx, 4
e5c77: mov      ecx, 9
e5c7c: rep movsd dword ptr es:[edi], dword ptr [esi]
e5c7e: dec      ebp
e5c7f: jne      0xe5c72
e5c81: mov      dword ptr [edi], eax
e5c83: mov      edx, dword ptr [0x2dbc04]
e5c89: mov      dword ptr [edi + 4], edx
e5c8c: mov      edx, dword ptr [0x2d1174]
e5c92: mov      dword ptr [edi + 8], edx
e5c95: mov      eax, dword ptr [0x2dbc10]
e5c9a: mov      dword ptr [edi + 0xc], eax
e5c9d: mov      dword ptr [edi + 0x10], 3
e5ca4: add      edi, 0x24
e5ca7: mov      dword ptr [0x2925ec], edi
e5cad: ret      
e5cae: ret      
e5caf: mov      ax, word ptr [edx - 2]
e5cb3: shr      eax, 1
e5cb5: and      eax, 0x7bef7bef
e5cba: mov      dword ptr [0x2dbc04], eax
e5cbf: sub      ecx, ecx
e5cc1: mov      cx, word ptr [edx]
e5cc4: add      edx, 2
e5cc7: mov      edi, 0x2d1178
e5ccc: mov      ebp, ecx
e5cce: mov      ebx, dword ptr [0x184564]
e5cd4: add      bx, word ptr [edx]
e5cd7: add      edx, 2
e5cda: add      ebx, ebx
e5cdc: lea      esi, [ebx*4 + 0x265f48]
e5ce3: movsd    dword ptr es:[edi], dword ptr [esi]
e5ce4: movsd    dword ptr es:[edi], dword ptr [esi]
e5ce5: mov      esi, dword ptr [ebx*8 + 0x267e90]
e5cec: mov      dword ptr [edi + 4], esi
e5cef: mov      esi, dword ptr [ebx*8 + 0x267e98]
e5cf6: mov      dword ptr [edi + 0xc], esi
e5cf9: add      edi, 0x1c
e5cfc: dec      ebp
e5cfd: jne      0xe5cce
e5cff: mov      edi, 0x2d1178
e5d04: mov      ebp, ecx
e5d06: mov      esi, edx
e5d08: fild     word ptr [esi]
e5d0a: fstp     dword ptr [edi + 0x18]
e5d0d: fild     word ptr [esi + 2]
e5d10: fstp     dword ptr [edi + 0x1c]
e5d13: add      esi, 4
e5d16: add      edi, 0x24
e5d19: dec      ebp
e5d1a: jne      0xe5d08
e5d1c: mov      edx, esi
e5d1e: mov      ebx, dword ptr [edx]
e5d20: add      edx, 4
e5d23: mov      dword ptr [0x2d1174], ebx
e5d29: mov      eax, ecx
e5d2b: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5d32: mov      edi, esi
e5d34: mov      ebx, dword ptr [0x1855c0]
e5d3a: mov      ecx, eax
e5d3c: mov      edx, dword ptr [edi]
e5d3e: add      edi, 4
e5d41: cmp      dword ptr [edx + 0xc], ebx
e5d44: jl       0xe5d4e
e5d46: dec      ecx
e5d47: jne      0xe5d3c
e5d49: jmp      0xe6586
e5d4e: mov      edi, dword ptr [0x2925ec]
e5d54: cmp      edi, 0x2d0df0
e5d5a: jge      0xe5d99
e5d5c: mov      edx, esi
e5d5e: mov      ebp, eax
e5d60: mov      esi, dword ptr [edx]
e5d62: add      edx, 4
e5d65: mov      ecx, 9
e5d6a: rep movsd dword ptr es:[edi], dword ptr [esi]
e5d6c: dec      ebp
e5d6d: jne      0xe5d60
e5d6f: mov      dword ptr [edi], eax
e5d71: mov      edx, dword ptr [0x2dbc04]
e5d77: mov      dword ptr [edi + 4], edx
e5d7a: mov      dword ptr [edi + 8], 0xffffffff
e5d81: mov      eax, dword ptr [0x2dbc10]
e5d86: mov      dword ptr [edi + 0xc], eax
e5d89: mov      dword ptr [edi + 0x10], 1
e5d90: add      edi, 0x24
e5d93: mov      dword ptr [0x2925ec], edi
e5d99: ret      
e5d9a: ret      
e5d9b: mov      ax, word ptr [edx - 2]
e5d9f: shr      eax, 1
e5da1: and      eax, 0x7bef7bef
e5da6: mov      dword ptr [0x2dbc04], eax
e5dab: sub      ecx, ecx
e5dad: mov      cx, word ptr [edx]
e5db0: add      edx, 2
e5db3: mov      edi, 0x2d1178
e5db8: mov      ebp, ecx
e5dba: mov      ebx, dword ptr [0x184564]
e5dc0: add      bx, word ptr [edx]
e5dc3: add      edx, 2
e5dc6: add      ebx, ebx
e5dc8: lea      esi, [ebx*4 + 0x265f48]
e5dcf: movsd    dword ptr es:[edi], dword ptr [esi]
e5dd0: movsd    dword ptr es:[edi], dword ptr [esi]
e5dd1: mov      esi, dword ptr [ebx*8 + 0x267e90]
e5dd8: mov      dword ptr [edi + 4], esi
e5ddb: mov      esi, dword ptr [ebx*8 + 0x267e98]
e5de2: mov      dword ptr [edi + 0xc], esi
e5de5: add      edi, 0x1c
e5de8: dec      ebp
e5de9: jne      0xe5dba
e5deb: mov      edi, 0x2d1178
e5df0: mov      ebp, ecx
e5df2: mov      esi, edx
e5df4: fild     word ptr [esi]
e5df6: fstp     dword ptr [edi + 0x18]
e5df9: fild     word ptr [esi + 2]
e5dfc: fstp     dword ptr [edi + 0x1c]
e5dff: add      esi, 4
e5e02: add      edi, 0x24
e5e05: dec      ebp
e5e06: jne      0xe5df4
e5e08: mov      edx, esi
e5e0a: mov      ebx, dword ptr [edx]
e5e0c: add      edx, 4
e5e0f: mov      dword ptr [0x2d1174], ebx
e5e15: mov      eax, ecx
e5e17: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5e1e: call     0xe90f9
e5e23: jle      0xe5e8c
e5e25: mov      edi, esi
e5e27: mov      ebx, dword ptr [0x1855c0]
e5e2d: mov      ecx, eax
e5e2f: mov      edx, dword ptr [edi]
e5e31: add      edi, 4
e5e34: cmp      dword ptr [edx + 0xc], ebx
e5e37: jl       0xe5e41
e5e39: dec      ecx
e5e3a: jne      0xe5e2f
e5e3c: jmp      0xe6586
e5e41: mov      edi, dword ptr [0x2925ec]
e5e47: cmp      edi, 0x2d0df0
e5e4d: jge      0xe5e8c
e5e4f: mov      edx, esi
e5e51: mov      ebp, eax
e5e53: mov      esi, dword ptr [edx]
e5e55: add      edx, 4
e5e58: mov      ecx, 9
e5e5d: rep movsd dword ptr es:[edi], dword ptr [esi]
e5e5f: dec      ebp
e5e60: jne      0xe5e53
e5e62: mov      dword ptr [edi], eax
e5e64: mov      edx, dword ptr [0x2dbc04]
e5e6a: mov      dword ptr [edi + 4], edx
e5e6d: mov      dword ptr [edi + 8], 0xffffffff
e5e74: mov      eax, dword ptr [0x2dbc10]
e5e79: mov      dword ptr [edi + 0xc], eax
e5e7c: mov      dword ptr [edi + 0x10], 1
e5e83: add      edi, 0x24
e5e86: mov      dword ptr [0x2925ec], edi
e5e8c: ret      
e5e8d: ret      
e5e8e: mov      ax, word ptr [edx - 2]
e5e92: shr      eax, 1
e5e94: and      eax, 0x7bef7bef
e5e99: mov      dword ptr [0x2dbc04], eax
e5e9e: sub      ecx, ecx
e5ea0: mov      cx, word ptr [edx]
e5ea3: add      edx, 2
e5ea6: mov      edi, 0x2d1178
e5eab: mov      ebp, ecx
e5ead: mov      ebx, dword ptr [0x184564]
e5eb3: add      bx, word ptr [edx]
e5eb6: add      ebx, ebx
e5eb8: add      edx, 2
e5ebb: lea      esi, [ebx*4 + 0x265f48]
e5ec2: movsd    dword ptr es:[edi], dword ptr [esi]
e5ec3: movsd    dword ptr es:[edi], dword ptr [esi]
e5ec4: lea      esi, [ebx*8 + 0x267e8c]
e5ecb: movsd    dword ptr es:[edi], dword ptr [esi]
e5ecc: movsd    dword ptr es:[edi], dword ptr [esi]
e5ecd: movsd    dword ptr es:[edi], dword ptr [esi]
e5ece: movsd    dword ptr es:[edi], dword ptr [esi]
e5ecf: add      edi, 0xc
e5ed2: dec      ebp
e5ed3: jne      0xe5ead
e5ed5: mov      edi, 0x2d1178
e5eda: mov      ebp, ecx
e5edc: mov      esi, edx
e5ede: fild     word ptr [esi]
e5ee0: fstp     dword ptr [edi + 0x18]
e5ee3: fild     word ptr [esi + 2]
e5ee6: fstp     dword ptr [edi + 0x1c]
e5ee9: add      esi, 4
e5eec: add      edi, 0x24
e5eef: dec      ebp
e5ef0: jne      0xe5ede
e5ef2: mov      edx, esi
e5ef4: mov      ebx, dword ptr [edx]
e5ef6: add      edx, 4
e5ef9: mov      dword ptr [0x2d1174], ebx
e5eff: mov      eax, ecx
e5f01: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5f08: call     0xe8aa8
e5f0d: jle      0xe5f76
e5f0f: mov      edi, esi
e5f11: mov      ebx, dword ptr [0x1855c0]
e5f17: mov      ecx, eax
e5f19: mov      edx, dword ptr [edi]
e5f1b: add      edi, 4
e5f1e: cmp      dword ptr [edx + 0xc], ebx
e5f21: jl       0xe5f2b
e5f23: dec      ecx
e5f24: jne      0xe5f19
e5f26: jmp      0xe6586
e5f2b: mov      edi, dword ptr [0x2925ec]
e5f31: cmp      edi, 0x2d0df0
e5f37: jge      0xe5f76
e5f39: mov      edx, esi
e5f3b: mov      ebp, eax
e5f3d: mov      esi, dword ptr [edx]
e5f3f: add      edx, 4
e5f42: mov      ecx, 9
e5f47: rep movsd dword ptr es:[edi], dword ptr [esi]
e5f49: dec      ebp
e5f4a: jne      0xe5f3d
e5f4c: mov      dword ptr [edi], eax
e5f4e: mov      edx, dword ptr [0x2dbc04]
e5f54: mov      dword ptr [edi + 4], edx
e5f57: mov      dword ptr [edi + 8], 0xffffffff
e5f5e: mov      eax, dword ptr [0x2dbc10]
e5f63: mov      dword ptr [edi + 0xc], eax
e5f66: mov      dword ptr [edi + 0x10], 1
e5f6d: add      edi, 0x24
e5f70: mov      dword ptr [0x2925ec], edi
e5f76: ret      
e5f77: ret      
e5f78: mov      ax, word ptr [edx - 2]
e5f7c: shr      eax, 1
e5f7e: and      eax, 0x7bef7bef
e5f83: mov      dword ptr [0x2dbc04], eax
e5f88: sub      ecx, ecx
e5f8a: mov      cx, word ptr [edx]
e5f8d: add      edx, 2
e5f90: mov      edi, 0x2d1178
e5f95: mov      ebp, ecx
e5f97: mov      ebx, dword ptr [0x184564]
e5f9d: add      bx, word ptr [edx]
e5fa0: add      ebx, ebx
e5fa2: add      edx, 2
e5fa5: lea      esi, [ebx*4 + 0x265f48]
e5fac: movsd    dword ptr es:[edi], dword ptr [esi]
e5fad: movsd    dword ptr es:[edi], dword ptr [esi]
e5fae: lea      esi, [ebx*8 + 0x267e8c]
e5fb5: movsd    dword ptr es:[edi], dword ptr [esi]
e5fb6: movsd    dword ptr es:[edi], dword ptr [esi]
e5fb7: movsd    dword ptr es:[edi], dword ptr [esi]
e5fb8: movsd    dword ptr es:[edi], dword ptr [esi]
e5fb9: add      edi, 0xc
e5fbc: dec      ebp
e5fbd: jne      0xe5f97
e5fbf: mov      edi, 0x2d1178
e5fc4: mov      ebp, ecx
e5fc6: mov      esi, edx
e5fc8: fild     word ptr [esi]
e5fca: fstp     dword ptr [edi + 0x18]
e5fcd: fild     word ptr [esi + 2]
e5fd0: fstp     dword ptr [edi + 0x1c]
e5fd3: add      esi, 4
e5fd6: add      edi, 0x24
e5fd9: dec      ebp
e5fda: jne      0xe5fc8
e5fdc: mov      edx, esi
e5fde: mov      ebx, dword ptr [edx]
e5fe0: add      edx, 4
e5fe3: mov      dword ptr [0x2d1174], ebx
e5fe9: mov      eax, ecx
e5feb: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e5ff2: call     0xe8aa8
e5ff7: jle      0xe6067
e5ff9: call     0xe90f9
e5ffe: jle      0xe6067
e6000: mov      edi, esi
e6002: mov      ebx, dword ptr [0x1855c0]
e6008: mov      ecx, eax
e600a: mov      edx, dword ptr [edi]
e600c: add      edi, 4
e600f: cmp      dword ptr [edx + 0xc], ebx
e6012: jl       0xe601c
e6014: dec      ecx
e6015: jne      0xe600a
e6017: jmp      0xe6586
e601c: mov      edi, dword ptr [0x2925ec]
e6022: cmp      edi, 0x2d0df0
e6028: jge      0xe6067
e602a: mov      edx, esi
e602c: mov      ebp, eax
e602e: mov      esi, dword ptr [edx]
e6030: add      edx, 4
e6033: mov      ecx, 9
e6038: rep movsd dword ptr es:[edi], dword ptr [esi]
e603a: dec      ebp
e603b: jne      0xe602e
e603d: mov      dword ptr [edi], eax
e603f: mov      edx, dword ptr [0x2dbc04]
e6045: mov      dword ptr [edi + 4], edx
e6048: mov      dword ptr [edi + 8], 0xffffffff
e604f: mov      eax, dword ptr [0x2dbc10]
e6054: mov      dword ptr [edi + 0xc], eax
e6057: mov      dword ptr [edi + 0x10], 1
e605e: add      edi, 0x24
e6061: mov      dword ptr [0x2925ec], edi
e6067: ret      
e6068: mov      ax, word ptr [edx - 2]
e606c: mov      dword ptr [0x2dbc04], eax
e6071: sub      ecx, ecx
e6073: mov      cx, word ptr [edx]
e6076: add      edx, 2
e6079: mov      edi, 0x2d1178
e607e: mov      ebp, ecx
e6080: mov      ebx, dword ptr [0x184564]
e6086: add      bx, word ptr [edx]
e6089: add      ebx, ebx
e608b: add      edx, 2
e608e: lea      esi, [ebx*4 + 0x265f48]
e6095: movsd    dword ptr es:[edi], dword ptr [esi]
e6096: movsd    dword ptr es:[edi], dword ptr [esi]
e6097: lea      esi, [ebx*8 + 0x267e8c]
e609e: movsd    dword ptr es:[edi], dword ptr [esi]
e609f: movsd    dword ptr es:[edi], dword ptr [esi]
e60a0: movsd    dword ptr es:[edi], dword ptr [esi]
e60a1: movsd    dword ptr es:[edi], dword ptr [esi]
e60a2: add      edi, 0xc
e60a5: dec      ebp
e60a6: jne      0xe6080
e60a8: mov      edi, 0x2d1178
e60ad: mov      ebp, ecx
e60af: mov      esi, edx
e60b1: fild     word ptr [esi]
e60b3: fstp     dword ptr [edi + 0x18]
e60b6: fild     word ptr [esi + 2]
e60b9: fstp     dword ptr [edi + 0x1c]
e60bc: add      esi, 4
e60bf: add      edi, 0x24
e60c2: dec      ebp
e60c3: jne      0xe60b1
e60c5: mov      edx, esi
e60c7: mov      ebx, dword ptr [edx]
e60c9: add      edx, 4
e60cc: mov      dword ptr [0x2d1174], ebx
e60d2: mov      eax, ecx
e60d4: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e60db: jmp      0xe66eb
e60e0: ret      
e60e1: mov      ax, word ptr [edx - 2]
e60e5: mov      dword ptr [0x2dbc04], eax
e60ea: sub      ecx, ecx
e60ec: mov      cx, word ptr [edx]
e60ef: add      edx, 2
e60f2: mov      edi, 0x2d1178
e60f7: mov      ebp, ecx
e60f9: mov      ebx, dword ptr [0x184564]
e60ff: add      bx, word ptr [edx]
e6102: add      ebx, ebx
e6104: add      edx, 2
e6107: lea      esi, [ebx*4 + 0x265f48]
e610e: movsd    dword ptr es:[edi], dword ptr [esi]
e610f: movsd    dword ptr es:[edi], dword ptr [esi]
e6110: lea      esi, [ebx*8 + 0x267e8c]
e6117: movsd    dword ptr es:[edi], dword ptr [esi]
e6118: movsd    dword ptr es:[edi], dword ptr [esi]
e6119: movsd    dword ptr es:[edi], dword ptr [esi]
e611a: movsd    dword ptr es:[edi], dword ptr [esi]
e611b: add      edi, 0xc
e611e: dec      ebp
e611f: jne      0xe60f9
e6121: mov      edi, 0x2d1178
e6126: mov      ebp, ecx
e6128: mov      esi, edx
e612a: fild     word ptr [esi]
e612c: fstp     dword ptr [edi + 0x18]
e612f: fild     word ptr [esi + 2]
e6132: fstp     dword ptr [edi + 0x1c]
e6135: add      esi, 4
e6138: add      edi, 0x24
e613b: dec      ebp
e613c: jne      0xe612a
e613e: mov      edx, esi
e6140: mov      ebx, dword ptr [edx]
e6142: add      edx, 4
e6145: mov      dword ptr [0x2d1174], ebx
e614b: mov      eax, ecx
e614d: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e6154: call     0xe90f9
e6159: jle      0xe6160
e615b: jmp      0xe66eb
e6160: ret      
e6161: mov      ax, word ptr [edx - 2]
e6165: mov      dword ptr [0x2dbc04], eax
e616a: sub      ecx, ecx
e616c: mov      cx, word ptr [edx]
e616f: add      edx, 2
e6172: mov      edi, 0x2d1178
e6177: mov      ebp, ecx
e6179: mov      ebx, dword ptr [0x184564]
e617f: add      bx, word ptr [edx]
e6182: add      ebx, ebx
e6184: add      edx, 2
e6187: lea      esi, [ebx*4 + 0x265f48]
e618e: movsd    dword ptr es:[edi], dword ptr [esi]
e618f: movsd    dword ptr es:[edi], dword ptr [esi]
e6190: lea      esi, [ebx*8 + 0x267e8c]
e6197: movsd    dword ptr es:[edi], dword ptr [esi]
e6198: movsd    dword ptr es:[edi], dword ptr [esi]
e6199: movsd    dword ptr es:[edi], dword ptr [esi]
e619a: movsd    dword ptr es:[edi], dword ptr [esi]
e619b: add      edi, 0xc
e619e: dec      ebp
e619f: jne      0xe6179
e61a1: mov      edi, 0x2d1178
e61a6: mov      ebp, ecx
e61a8: mov      esi, edx
e61aa: fild     word ptr [esi]
e61ac: fstp     dword ptr [edi + 0x18]
e61af: fild     word ptr [esi + 2]
e61b2: fstp     dword ptr [edi + 0x1c]
e61b5: add      esi, 4
e61b8: add      edi, 0x24
e61bb: dec      ebp
e61bc: jne      0xe61aa
e61be: mov      edx, esi
e61c0: mov      ebx, dword ptr [edx]
e61c2: add      edx, 4
e61c5: mov      dword ptr [0x2d1174], ebx
e61cb: mov      eax, ecx
e61cd: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e61d4: call     0xe8aa8
e61d9: jle      0xe61e0
e61db: jmp      0xe66eb
e61e0: ret      
e61e1: mov      ax, word ptr [edx - 2]
e61e5: mov      dword ptr [0x2dbc04], eax
e61ea: sub      ecx, ecx
e61ec: mov      cx, word ptr [edx]
e61ef: add      edx, 2
e61f2: mov      edi, 0x2d1178
e61f7: mov      ebp, ecx
e61f9: mov      ebx, dword ptr [0x184564]
e61ff: add      bx, word ptr [edx]
e6202: add      ebx, ebx
e6204: add      edx, 2
e6207: lea      esi, [ebx*4 + 0x265f48]
e620e: movsd    dword ptr es:[edi], dword ptr [esi]
e620f: movsd    dword ptr es:[edi], dword ptr [esi]
e6210: lea      esi, [ebx*8 + 0x267e8c]
e6217: movsd    dword ptr es:[edi], dword ptr [esi]
e6218: movsd    dword ptr es:[edi], dword ptr [esi]
e6219: movsd    dword ptr es:[edi], dword ptr [esi]
e621a: movsd    dword ptr es:[edi], dword ptr [esi]
e621b: add      edi, 0xc
e621e: dec      ebp
e621f: jne      0xe61f9
e6221: mov      edi, 0x2d1178
e6226: mov      ebp, ecx
e6228: mov      esi, edx
e622a: fild     word ptr [esi]
e622c: fstp     dword ptr [edi + 0x18]
e622f: fild     word ptr [esi + 2]
e6232: fstp     dword ptr [edi + 0x1c]
e6235: add      esi, 4
e6238: add      edi, 0x24
e623b: dec      ebp
e623c: jne      0xe622a
e623e: mov      edx, esi
e6240: mov      ebx, dword ptr [edx]
e6242: add      edx, 4
e6245: mov      dword ptr [0x2d1174], ebx
e624b: mov      eax, ecx
e624d: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e6254: call     0xe8aa8
e6259: jle      0xe6267
e625b: call     0xe90f9
e6260: jle      0xe6267
e6262: jmp      0xe66eb
e6267: ret      
e6268: mov      ax, word ptr [edx - 2]
e626c: shr      eax, 1
e626e: and      eax, 0x7bef7bef
e6273: mov      dword ptr [0x2dbc04], eax
e6278: sub      ecx, ecx
e627a: mov      cx, word ptr [edx]
e627d: add      edx, 2
e6280: mov      edi, 0x2d1178
e6285: mov      ebp, ecx
e6287: mov      ebx, dword ptr [0x184564]
e628d: add      bx, word ptr [edx]
e6290: add      edx, 2
e6293: add      ebx, ebx
e6295: lea      esi, [ebx*4 + 0x265f48]
e629c: movsd    dword ptr es:[edi], dword ptr [esi]
e629d: movsd    dword ptr es:[edi], dword ptr [esi]
e629e: mov      esi, dword ptr [ebx*8 + 0x267e90]
e62a5: mov      dword ptr [edi + 4], esi
e62a8: mov      esi, dword ptr [ebx*8 + 0x267e98]
e62af: mov      dword ptr [edi + 0xc], esi
e62b2: add      edi, 0x1c
e62b5: dec      ebp
e62b6: jne      0xe6287
e62b8: mov      eax, ecx
e62ba: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e62c1: mov      edi, dword ptr [0x2925ec]
e62c7: cmp      edi, 0x2d0df0
e62cd: jge      0xe630c
e62cf: mov      edx, esi
e62d1: mov      ebp, eax
e62d3: mov      esi, dword ptr [edx]
e62d5: add      edx, 4
e62d8: mov      ecx, 9
e62dd: rep movsd dword ptr es:[edi], dword ptr [esi]
e62df: dec      ebp
e62e0: jne      0xe62d3
e62e2: mov      dword ptr [edi], eax
e62e4: mov      edx, dword ptr [0x2dbc04]
e62ea: mov      dword ptr [edi + 4], edx
e62ed: mov      dword ptr [edi + 8], 0xffffffff
e62f4: mov      eax, dword ptr [0x2dbc10]
e62f9: mov      dword ptr [edi + 0xc], eax
e62fc: mov      dword ptr [edi + 0x10], 1
e6303: add      edi, 0x24
e6306: mov      dword ptr [0x2925ec], edi
e630c: ret      
e630d: mov      ax, word ptr [edx - 2]
e6311: shr      eax, 1
e6313: and      eax, 0x7bef7bef
e6318: mov      dword ptr [0x2dbc04], eax
e631d: sub      ecx, ecx
e631f: mov      cx, word ptr [edx]
e6322: add      edx, 2
e6325: mov      edi, 0x2d1178
e632a: mov      ebp, ecx
e632c: mov      ebx, dword ptr [0x184564]
e6332: add      bx, word ptr [edx]
e6335: add      edx, 2
e6338: add      ebx, ebx
e633a: lea      esi, [ebx*4 + 0x265f48]
e6341: movsd    dword ptr es:[edi], dword ptr [esi]
e6342: movsd    dword ptr es:[edi], dword ptr [esi]
e6343: mov      esi, dword ptr [ebx*8 + 0x267e90]
e634a: mov      dword ptr [edi + 4], esi
e634d: mov      esi, dword ptr [ebx*8 + 0x267e98]
e6354: mov      dword ptr [edi + 0xc], esi
e6357: add      edi, 0x1c
e635a: dec      ebp
e635b: jne      0xe632c
e635d: mov      eax, ecx
e635f: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e6366: call     0xe8c21
e636b: jle      0xe63b8
e636d: mov      edi, dword ptr [0x2925ec]
e6373: cmp      edi, 0x2d0df0
e6379: jge      0xe63b8
e637b: mov      edx, esi
e637d: mov      ebp, eax
e637f: mov      esi, dword ptr [edx]
e6381: add      edx, 4
e6384: mov      ecx, 9
e6389: rep movsd dword ptr es:[edi], dword ptr [esi]
e638b: dec      ebp
e638c: jne      0xe637f
e638e: mov      dword ptr [edi], eax
e6390: mov      edx, dword ptr [0x2dbc04]
e6396: mov      dword ptr [edi + 4], edx
e6399: mov      dword ptr [edi + 8], 0xffffffff
e63a0: mov      eax, dword ptr [0x2dbc10]
e63a5: mov      dword ptr [edi + 0xc], eax
e63a8: mov      dword ptr [edi + 0x10], 1
e63af: add      edi, 0x24
e63b2: mov      dword ptr [0x2925ec], edi
e63b8: ret      
e63b9: mov      ax, word ptr [edx - 2]
e63bd: shr      eax, 1
e63bf: and      eax, 0x7bef7bef
e63c4: mov      dword ptr [0x2dbc04], eax
e63c9: sub      ecx, ecx
e63cb: mov      cx, word ptr [edx]
e63ce: add      edx, 2
e63d1: mov      edi, 0x2d1178
e63d6: mov      ebp, ecx
e63d8: mov      ebx, dword ptr [0x184564]
e63de: add      bx, word ptr [edx]
e63e1: add      ebx, ebx
e63e3: add      edx, 2
e63e6: lea      esi, [ebx*4 + 0x265f48]
e63ed: movsd    dword ptr es:[edi], dword ptr [esi]
e63ee: movsd    dword ptr es:[edi], dword ptr [esi]
e63ef: lea      esi, [ebx*8 + 0x267e8c]
e63f6: movsd    dword ptr es:[edi], dword ptr [esi]
e63f7: movsd    dword ptr es:[edi], dword ptr [esi]
e63f8: movsd    dword ptr es:[edi], dword ptr [esi]
e63f9: movsd    dword ptr es:[edi], dword ptr [esi]
e63fa: add      edi, 0xc
e63fd: dec      ebp
e63fe: jne      0xe63d8
e6400: mov      eax, ecx
e6402: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e6409: call     0xe87e0
e640e: jle      0xe645b
e6410: mov      edi, dword ptr [0x2925ec]
e6416: cmp      edi, 0x2d0df0
e641c: jge      0xe645b
e641e: mov      edx, esi
e6420: mov      ebp, eax
e6422: mov      esi, dword ptr [edx]
e6424: add      edx, 4
e6427: mov      ecx, 9
e642c: rep movsd dword ptr es:[edi], dword ptr [esi]
e642e: dec      ebp
e642f: jne      0xe6422
e6431: mov      dword ptr [edi], eax
e6433: mov      edx, dword ptr [0x2dbc04]
e6439: mov      dword ptr [edi + 4], edx
e643c: mov      dword ptr [edi + 8], 0xffffffff
e6443: mov      eax, dword ptr [0x2dbc10]
e6448: mov      dword ptr [edi + 0xc], eax
e644b: mov      dword ptr [edi + 0x10], 1
e6452: add      edi, 0x24
e6455: mov      dword ptr [0x2925ec], edi
e645b: ret      
e645c: mov      ax, word ptr [edx - 2]
e6460: shr      eax, 1
e6462: and      eax, 0x7bef7bef
e6467: mov      dword ptr [0x2dbc04], eax
e646c: sub      ecx, ecx
e646e: mov      cx, word ptr [edx]
e6471: add      edx, 2
e6474: mov      edi, 0x2d1178
e6479: mov      ebp, ecx
e647b: mov      ebx, dword ptr [0x184564]
e6481: add      bx, word ptr [edx]
e6484: add      ebx, ebx
e6486: add      edx, 2
e6489: lea      esi, [ebx*4 + 0x265f48]
e6490: movsd    dword ptr es:[edi], dword ptr [esi]
e6491: movsd    dword ptr es:[edi], dword ptr [esi]
e6492: lea      esi, [ebx*8 + 0x267e8c]
e6499: movsd    dword ptr es:[edi], dword ptr [esi]
e649a: movsd    dword ptr es:[edi], dword ptr [esi]
e649b: movsd    dword ptr es:[edi], dword ptr [esi]
e649c: movsd    dword ptr es:[edi], dword ptr [esi]
e649d: add      edi, 0xc
e64a0: dec      ebp
e64a1: jne      0xe647b
e64a3: mov      eax, ecx
e64a5: mov      esi, dword ptr [ecx*4 + 0x184fe8]
e64ac: call     0xe87e0
e64b1: jle      0xe6505
e64b3: call     0xe8c21
e64b8: jle      0xe6505
e64ba: mov      edi, dword ptr [0x2925ec]
e64c0: cmp      edi, 0x2d0df0
e64c6: jge      0xe6505
e64c8: mov      edx, esi
e64ca: mov      ebp, eax
e64cc: mov      esi, dword ptr [edx]
e64ce: add      edx, 4
e64d1: mov      ecx, 9
e64d6: rep movsd dword ptr es:[edi], dword ptr [esi]
e64d8: dec      ebp
e64d9: jne      0xe64cc
e64db: mov      dword ptr [edi], eax
e64dd: mov      edx, dword ptr [0x2dbc04]
e64e3: mov      dword ptr [edi + 4], edx
e64e6: mov      dword ptr [edi + 8], 0xffffffff
e64ed: mov      eax, dword ptr [0x2dbc10]
e64f2: mov      dword ptr [edi + 0xc], eax
e64f5: mov      dword ptr [edi + 0x10], 1
e64fc: add      edi, 0x24
e64ff: mov      dword ptr [0x2925ec], edi
e6505: ret      
e6506: ret      
e6507: ret      
e6508: push     eax
e6509: mov      edi, esi
e650b: mov      ebp, ecx
e650d: dec      ebp
e650e: mov      eax, dword ptr [edi + 0x3c]
e6511: mov      ebx, dword ptr [edi + 0x40]
e6514: sub      eax, dword ptr [edi + 0x18]
e6517: sub      ebx, dword ptr [edi + 0x1c]
e651a: cmp      eax, 0x2000
e651f: jg       0xe6528
e6521: cmp      eax, 0xffffe000
e6526: jge      0xe652f
e6528: add      dword ptr [edi + 0x3c], 0x4000
e652f: cmp      ebx, 0x2000
e6535: jg       0xe653f
e6537: cmp      ebx, 0xffffe000
e653d: jge      0xe6546
e653f: add      dword ptr [edi + 0x40], 0x4000
e6546: add      edi, 0x24
e6549: dec      ebp
e654a: jne      0xe650e
e654c: mov      eax, dword ptr [esi + 0x18]
e654f: mov      ebx, dword ptr [esi + 0x1c]
e6552: sub      eax, dword ptr [edi + 0x18]
e6555: sub      ebx, dword ptr [edi + 0x1c]
e6558: cmp      eax, 0x2000
e655d: jg       0xe6566
e655f: cmp      eax, 0xffffe000
e6564: jge      0xe656d
e6566: add      dword ptr [esi + 0x18], 0x4000
e656d: cmp      ebx, 0x2000
e6573: jg       0xe657d
e6575: cmp      ebx, 0xffffe000
e657b: jge      0xe6584
e657d: add      dword ptr [esi + 0x1c], 0x4000
e6584: pop      eax
e6585: ret      
e6586: ret      
e6587: ret      
e6588: push     ebp
e6589: mov      dword ptr [0x292044], 0xe676e
e6593: call     dword ptr [0x1854e8]
e6599: mov      dword ptr [0x292040], 0
e65a3: call     0xe6687
e65a8: call     dword ptr [0x1854ec]
e65ae: mov      dword ptr [0x292044], 0xe67f0
e65b8: call     dword ptr [0x1854f0]
e65be: mov      dword ptr [0x292040], 5
e65c8: call     0xe6687
e65cd: call     dword ptr [0x1854f4]
e65d3: mov      dword ptr [0x292044], 0xe66eb
e65dd: call     dword ptr [0x185510]
e65e3: mov      dword ptr [0x292040], 4
e65ed: call     0xe6687
e65f2: call     dword ptr [0x185514]
e65f8: call     dword ptr [0x1854d8]
e65fe: mov      dword ptr [0x292044], 0xe676e
e6608: call     dword ptr [0x1854e8]
e660e: mov      dword ptr [0x292040], 6
e6618: call     0xe6687
e661d: call     dword ptr [0x1854ec]
e6623: call     dword ptr [0x1854f8]
e6629: mov      dword ptr [0x292040], 1
e6633: call     0xe6687
e6638: call     dword ptr [0x1854fc]
e663e: mov      dword ptr [0x292044], 0xe66eb
e6648: call     dword ptr [0x185500]
e664e: mov      dword ptr [0x292040], 2
e6658: call     0xe6687
e665d: call     dword ptr [0x185504]
e6663: call     dword ptr [0x185508]
e6669: mov      dword ptr [0x292040], 3
e6673: call     0xe6687
e6678: call     dword ptr [0x18550c]
e667e: call     dword ptr [0x1854d4]
e6684: pop      ebp
e6685: ret      
e6686: ret      
e6687: mov      esi, dword ptr [0x2925ec]
e668d: cmp      esi, 0x2925f0
e6693: jle      0xe66ea
e6695: sub      esi, 0x24
e6698: mov      ebp, esi
e669a: mov      eax, dword ptr [esi]
e669c: mov      ecx, eax
e669e: imul     ecx, ecx, 0x24
e66a1: sub      esi, ecx
e66a3: mov      edx, dword ptr [ebp + 0x10]
e66a6: cmp      dword ptr [0x292040], edx
e66ac: jne      0xe668d
e66ae: push     esi
e66af: mov      ecx, eax
e66b1: mov      edx, 0x18504c
e66b6: mov      dword ptr [edx], esi
e66b8: add      edx, 4
e66bb: add      esi, 0x24
e66be: dec      ecx
e66bf: jne      0xe66b6
e66c1: mov      edx, dword ptr [ebp + 4]
e66c4: mov      dword ptr [0x2dbc04], edx
e66ca: mov      edx, dword ptr [ebp + 8]
e66cd: mov      dword ptr [0x2d1174], edx
e66d3: mov      edx, dword ptr [ebp + 0xc]
e66d6: mov      dword ptr [0x2dbc10], edx
e66dc: mov      esi, 0x18504c
e66e1: call     dword ptr [0x292044]
e66e7: pop      esi
e66e8: jmp      0xe668d
e66ea: ret      
e66eb: mov      edi, 0x292048
e66f0: mov      ecx, eax
e66f2: mov      ebp, dword ptr [esi]
e66f4: add      esi, 4
e66f7: fld      dword ptr [ebp]
e66fa: fadd     dword ptr [0x1855c8]
e6700: fld      dword ptr [ebp + 4]
e6703: fadd     dword ptr [0x1855cc]
e6709: fstp     dword ptr [edi + 4]
e670c: fstp     dword ptr [edi]
e670e: fld      dword ptr [ebp + 0x14]
e6711: fmul     dword ptr [0x185590]
e6717: fst      dword ptr [edi + 0x20]
e671a: fmul     dword ptr [0x1854b8]
e6720: fld      dword ptr [ebp + 0x18]
e6723: fmul     st(1)
e6725: fstp     dword ptr [edi + 0x24]
e6728: fld      dword ptr [ebp + 0x1c]
e672b: fmulp    st(1)
e672d: fstp     dword ptr [edi + 0x28]
e6730: add      edi, 0x3c
e6733: dec      ecx
e6734: jne      0xe66f2
e6736: mov      ebx, dword ptr [0x2d1174]
e673c: cmp      dword ptr [0x1847c8], ebx
e6742: je       0xe6761
e6744: mov      dword ptr [0x1847c8], ebx
e674a: push     eax
e674b: mov      eax, dword ptr [0x2d1174]
e6750: call     0xe6a8e
e6755: mov      eax, dword ptr [0x1847cc]
e675a: call     dword ptr [0x185524]
e6760: pop      eax
e6761: push     0x292048
e6766: push     eax
e6767: call     dword ptr [0x18551c]
e676d: ret      
e676e: mov      edi, 0x292048
e6773: mov      ecx, eax
e6775: mov      ebp, dword ptr [esi]
e6777: add      esi, 4
e677a: fld      dword ptr [ebp]
e677d: fadd     dword ptr [0x1855c8]
e6783: fld      dword ptr [ebp + 4]
e6786: fadd     dword ptr [0x1855cc]
e678c: fstp     dword ptr [edi + 4]
e678f: fstp     dword ptr [edi]
e6791: fld      dword ptr [ebp + 0x14]
e6794: fmul     dword ptr [0x185590]
e679a: fstp     dword ptr [edi + 0x20]
e679d: add      edi, 0x3c
e67a0: dec      ecx
e67a1: jne      0xe6775
e67a3: push     eax
e67a4: mov      ebx, dword ptr [0x2dbc04]
e67aa: mov      ecx, dword ptr [0x2dbc04]
e67b0: and      ebx, 0xf800
e67b6: shr      ebx, 0xb
e67b9: mov      eax, dword ptr [ebx*4 + 0x1848d4]
e67c0: mov      ebx, ecx
e67c2: and      ebx, 0x7e0
e67c8: shr      ebx, 5
e67cb: or       eax, dword ptr [ebx*4 + 0x184954]
e67d2: and      ecx, 0x1f
e67d5: or       eax, dword ptr [ecx*4 + 0x184a54]
e67dc: call     dword ptr [0x185520]
e67e2: pop      eax
e67e3: push     0x292048
e67e8: push     eax
e67e9: call     dword ptr [0x18551c]
e67ef: ret      
e67f0: mov      edi, 0x292048
e67f5: mov      ecx, eax
e67f7: push     eax
e67f8: mov      ebp, dword ptr [esi]
e67fa: add      esi, 4
e67fd: fld      dword ptr [ebp]
e6800: fadd     dword ptr [0x1855c8]
e6806: fld      dword ptr [ebp + 4]
e6809: fadd     dword ptr [0x1855cc]
e680f: fstp     dword ptr [edi + 4]
e6812: fstp     dword ptr [edi]
e6814: fld      dword ptr [ebp + 0x14]
e6817: fmul     dword ptr [0x185590]
e681d: fstp     dword ptr [edi + 0x20]
e6820: fld      dword ptr [ebp + 0x18]
e6823: fistp    dword ptr [0x1847d0]
e6829: mov      eax, dword ptr [0x1847d0]
e682e: sar      eax, 8
e6831: mov      ebx, dword ptr [0x2dbc10]
e6837: mov      ax, word ptr [ebx + eax*2]
e683b: mov      ebx, eax
e683d: mov      edx, eax
e683f: shr      eax, 0xb
e6842: shr      ebx, 5
e6845: and      eax, 0x1f
e6848: and      ebx, 0x3f
e684b: and      edx, 0x1f
e684e: mov      eax, dword ptr [eax*8 + 0x1847d4]
e6855: mov      ebx, dword ptr [ebx*4 + 0x1847d4]
e685c: mov      edx, dword ptr [edx*8 + 0x1847d4]
e6863: mov      dword ptr [edi + 0xc], eax
e6866: mov      dword ptr [edi + 0x10], ebx
e6869: mov      dword ptr [edi + 0x14], edx
e686c: add      edi, 0x3c
e686f: dec      ecx
e6870: jne      0xe67f8
e6872: pop      eax
e6873: push     0x292048
e6878: push     eax
e6879: call     dword ptr [0x18551c]
e687f: ret      
e6880: push     ebp
e6881: push     esi
e6882: mov      eax, dword ptr [esi]
e6884: mov      ebx, dword ptr [esi + 4]
e6887: mov      ecx, dword ptr [esi + 8]
e688a: sub      eax, dword ptr [0x1843b4]
e6890: sub      ebx, dword ptr [0x1843b8]
e6896: sub      ecx, dword ptr [0x1843bc]
e689c: mov      dword ptr [0x184588], eax
e68a1: mov      dword ptr [0x18458c], ebx
e68a7: mov      dword ptr [0x184590], ecx
e68ad: mov      esi, 0x184588
e68b2: mov      ebx, 0x1843cc
e68b7: call     0xe208a
e68bc: pop      esi
e68bd: cmp      ebx, dword ptr [0x185574]
e68c3: jle      0xe6929
e68c5: mov      dword ptr [esi], eax
e68c7: mov      dword ptr [esi + 4], ebx
e68ca: mov      dword ptr [esi + 8], ecx
e68cd: mov      eax, dword ptr [esi + 0x24]
e68d0: mov      dword ptr [0x2d1174], eax
e68d5: call     0xe938f
e68da: jle      0xe6929
e68dc: mov      edi, dword ptr [0x2925ec]
e68e2: cmp      edi, 0x2d0df0
e68e8: jge      0xe6929
e68ea: mov      edx, esi
e68ec: mov      ebp, eax
e68ee: mov      esi, dword ptr [edx]
e68f0: add      edx, 4
e68f3: mov      ecx, 9
e68f8: rep movsd dword ptr es:[edi], dword ptr [esi]
e68fa: dec      ebp
e68fb: jne      0xe68ee
e68fd: mov      dword ptr [edi], eax
e68ff: mov      edx, dword ptr [0x2dbc04]
e6905: mov      dword ptr [edi + 4], edx
e6908: mov      edx, dword ptr [0x2d1174]
e690e: mov      dword ptr [edi + 8], edx
e6911: mov      eax, dword ptr [0x2dbc10]
e6916: mov      dword ptr [edi + 0xc], eax
e6919: mov      dword ptr [edi + 0x10], 2
e6920: add      edi, 0x24
e6923: mov      dword ptr [0x2925ec], edi
e6929: pop      ebp
e692a: ret      
e692b: push     ebp
e692c: push     esi
e692d: mov      eax, dword ptr [esi]
e692f: mov      ebx, dword ptr [esi + 4]
e6932: mov      ecx, dword ptr [esi + 8]
e6935: sub      eax, dword ptr [0x1843b4]
e693b: sub      ebx, dword ptr [0x1843b8]
e6941: sub      ecx, dword ptr [0x1843bc]
e6947: mov      dword ptr [0x184588], eax
e694c: mov      dword ptr [0x18458c], ebx
e6952: mov      dword ptr [0x184590], ecx
e6958: mov      esi, 0x184588
e695d: mov      ebx, 0x1843cc
e6962: call     0xe208a
e6967: pop      esi
e6968: cmp      ebx, dword ptr [0x185574]
e696e: jle      0xe69d4
e6970: mov      dword ptr [esi], eax
e6972: mov      dword ptr [esi + 4], ebx
e6975: mov      dword ptr [esi + 8], ecx
e6978: mov      eax, dword ptr [esi + 0x24]
e697b: mov      dword ptr [0x2d1174], eax
e6980: call     0xe938f
e6985: jle      0xe69d4
e6987: mov      edi, dword ptr [0x2925ec]
e698d: cmp      edi, 0x2d0df0
e6993: jge      0xe69d4
e6995: mov      edx, esi
e6997: mov      ebp, eax
e6999: mov      esi, dword ptr [edx]
e699b: add      edx, 4
e699e: mov      ecx, 9
e69a3: rep movsd dword ptr es:[edi], dword ptr [esi]
e69a5: dec      ebp
e69a6: jne      0xe6999
e69a8: mov      dword ptr [edi], eax
e69aa: mov      edx, dword ptr [0x2dbc04]
e69b0: mov      dword ptr [edi + 4], edx
e69b3: mov      edx, dword ptr [0x2d1174]
e69b9: mov      dword ptr [edi + 8], edx
e69bc: mov      eax, dword ptr [0x2dbc10]
e69c1: mov      dword ptr [edi + 0xc], eax
e69c4: mov      dword ptr [edi + 0x10], 3
e69cb: add      edi, 0x24
e69ce: mov      dword ptr [0x2925ec], edi
e69d4: pop      ebp
e69d5: ret      
e69d6: push     ebp
e69d7: push     esi
e69d8: mov      eax, dword ptr [esi]
e69da: mov      ebx, dword ptr [esi + 4]
e69dd: mov      ecx, dword ptr [esi + 8]
e69e0: sub      eax, dword ptr [0x1843b4]
e69e6: sub      ebx, dword ptr [0x1843b8]
e69ec: sub      ecx, dword ptr [0x1843bc]
e69f2: mov      dword ptr [0x184588], eax
e69f7: mov      dword ptr [0x18458c], ebx
e69fd: mov      dword ptr [0x184590], ecx
e6a03: mov      esi, 0x184588
e6a08: mov      ebx, 0x1843cc
e6a0d: call     0xe208a
e6a12: pop      esi
e6a13: cmp      ebx, dword ptr [0x185574]
e6a19: jle      0xe6a7f
e6a1b: mov      dword ptr [esi], eax
e6a1d: mov      dword ptr [esi + 4], ebx
e6a20: mov      dword ptr [esi + 8], ecx
e6a23: mov      eax, dword ptr [esi + 0x24]
e6a26: mov      dword ptr [0x2d1174], eax
e6a2b: call     0xe938f
e6a30: jle      0xe6a7f
e6a32: mov      edi, dword ptr [0x2925ec]
e6a38: cmp      edi, 0x2d0df0
e6a3e: jge      0xe6a7f
e6a40: mov      edx, esi
e6a42: mov      ebp, eax
e6a44: mov      esi, dword ptr [edx]
e6a46: add      edx, 4
e6a49: mov      ecx, 9
e6a4e: rep movsd dword ptr es:[edi], dword ptr [esi]
e6a50: dec      ebp
e6a51: jne      0xe6a44
e6a53: mov      dword ptr [edi], eax
e6a55: mov      edx, dword ptr [0x2dbc04]
e6a5b: mov      dword ptr [edi + 4], edx
e6a5e: mov      edx, dword ptr [0x2d1174]
e6a64: mov      dword ptr [edi + 8], edx
e6a67: mov      eax, dword ptr [0x2dbc10]
e6a6c: mov      dword ptr [edi + 0xc], eax
e6a6f: mov      dword ptr [edi + 0x10], 4
e6a76: add      edi, 0x24
e6a79: mov      dword ptr [0x2925ec], edi
e6a7f: pop      ebp
e6a80: ret      
e6a81: push     ebp
e6a82: mov      dword ptr [0x2d1174], eax
e6a87: call     0xe6a8e
e6a8c: pop      ebp
e6a8d: ret      
e6a8e: inc      dword ptr [0x1855e0]
e6a94: mov      ebx, dword ptr [0x2d1174]
e6a9a: mov      ecx, dword ptr [0x1855e0]
e6aa0: shl      ebx, 5
e6aa3: mov      dword ptr [ebx + 0x1855f8], ecx
e6aa9: cmp      word ptr [ebx + 0x1855fc], -1
e6ab1: jne      0xe6b5b
e6ab7: sub      ecx, ecx
e6ab9: mov      edx, dword ptr [0x1855e0]
e6abf: mov      esi, 0x1850b8
e6ac4: cmp      dword ptr [esi], edx
e6ac6: jg       0xe6ace
e6ac8: mov      edx, dword ptr [esi]
e6aca: mov      eax, ecx
e6acc: mov      edi, esi
e6ace: inc      ecx
e6acf: add      esi, 0x10
e6ad2: cmp      dword ptr [0x1850b4], ecx
e6ad8: jne      0xe6ac4
e6ada: cmp      dword ptr [edi + 4], -1
e6ade: je       0xe6aef
e6ae0: mov      edx, dword ptr [edi + 4]
e6ae3: shl      edx, 5
e6ae6: mov      word ptr [edx + 0x1855fc], 0xffff
e6aef: mov      dword ptr [0x1847cc], eax
e6af4: mov      word ptr [ebx + 0x1855fc], ax
e6afb: mov      eax, dword ptr [0x2d1174]
e6b00: mov      dword ptr [edi + 4], eax
e6b03: cmp      dword ptr [ebx + 0x1855ec], 0
e6b0a: jne      0xe6b17
e6b0c: mov      ebx, dword ptr [0x2d1174]
e6b12: call     0xe6c20
e6b17: mov      ebx, dword ptr [0x2d1174]
e6b1d: shl      ebx, 5
e6b20: mov      eax, dword ptr [0x1847cc]
e6b25: mov      edx, dword ptr [ebx + 0x1855ec]
e6b2b: inc      dword ptr [0x1855e8]
e6b31: call     dword ptr [0x185528]
e6b37: mov      eax, dword ptr [0x1847cc]
e6b3c: shl      eax, 4
e6b3f: mov      edx, dword ptr [eax + 0x1850b8]
e6b45: cmp      edx, dword ptr [0x1855e4]
e6b4b: jg       0xe6b81
e6b4d: mov      ecx, dword ptr [0x1855e0]
e6b53: mov      dword ptr [eax + 0x1850b8], ecx
e6b59: jmp      0xe6b81
e6b5b: sub      eax, eax
e6b5d: mov      ebx, dword ptr [0x2d1174]
e6b63: shl      ebx, 5
e6b66: mov      ax, word ptr [ebx + 0x1855fc]
e6b6d: mov      ecx, dword ptr [0x1855e0]
e6b73: mov      dword ptr [0x1847cc], eax
e6b78: shl      eax, 4
e6b7b: mov      dword ptr [eax + 0x1850b8], ecx
e6b81: ret      
e6b82: shl      eax, 0x11
e6b85: mov      esi, edx
e6b87: lea      edi, [eax + 0x10c00000]
e6b8d: add      esi, 0x20
e6b90: mov      ecx, 0x20000
e6b95: add      edi, 0x20
e6b98: fld      qword ptr [esi - 0x20]
e6b9b: fld      qword ptr [esi - 0x18]
e6b9e: fld      qword ptr [esi - 0x10]
e6ba1: fld      qword ptr [esi - 8]
e6ba4: add      esi, 0x20
e6ba7: fstp     qword ptr [edi - 8]
e6baa: fstp     qword ptr [edi - 0x10]
e6bad: fstp     qword ptr [edi - 0x18]
e6bb0: fstp     qword ptr [edi - 0x20]
e6bb3: sub      ecx, 0x20
e6bb6: jne      0xe6b95
e6bb8: ret      
e6bb9: push     ebp
e6bba: cmp      eax, dword ptr [0x18554c]
e6bc0: ja       0xe6c13
e6bc2: cmp      ebx, dword ptr [0x185550]
e6bc8: ja       0xe6c13
e6bca: cmp      ecx, dword ptr [0x185574]
e6bd0: jle      0xe6c13
e6bd2: mov      ebp, ecx
e6bd4: mov      edi, dword ptr [0x185540]
e6bda: imul     ebx, dword ptr [0x185544]
e6be1: add      edi, ebx
e6be3: mov      ax, word ptr [edi + eax*2]
e6be7: mov      ecx, eax
e6be9: and      eax, 0xfff
e6bee: shr      ecx, 0xc
e6bf1: add      eax, 0x1000
e6bf6: and      ecx, 0xf
e6bf9: shl      eax, cl
e6bfb: imul     dword ptr [0x185574]
e6c01: shrd     eax, edx, 0xc
e6c05: sar      eax, 2
e6c08: cmp      ebp, eax
e6c0a: jge      0xe6c13
e6c0c: pop      ebp
e6c0d: mov      eax, 1
e6c12: ret      
e6c13: pop      ebp
e6c14: sub      eax, eax
e6c16: ret      
e6c17: ret      
e6c18: ret      
e6c19: ret      
e6c1a: ret      
e6c1b: ret      
e6c1c: ret      
e6c1d: ret      
e6c1e: ret      
e6c1f: ret      
e6c20: pushal   
e6c21: inc      dword ptr [0x1855e0]
e6c27: sub      ecx, ecx
e6c29: mov      esi, dword ptr [0x1855d0]
e6c2f: mov      edx, dword ptr [0x1855e0]
e6c35: mov      edi, dword ptr [esi]
e6c37: test     edi, edi
e6c39: je       0xe6c68
e6c3b: cmp      dword ptr [edi + 0xc], edx
e6c3e: jg       0xe6c4b
e6c40: cmp      byte ptr [edi + 0x12], 0
e6c44: jne      0xe6c4b
e6c46: mov      edx, dword ptr [edi + 0xc]
e6c49: mov      eax, ecx
e6c4b: add      esi, 4
e6c4e: inc      ecx
e6c4f: cmp      dword ptr [0x2dbc24], ecx
e6c55: jne      0xe6c35
e6c57: mov      esi, dword ptr [0x1855d0]
e6c5d: mov      edi, dword ptr [esi + eax*4]
e6c60: mov      dword ptr [edi], 0
e6c66: jmp      0xe6c6a
e6c68: mov      eax, ecx
e6c6a: mov      esi, dword ptr [0x1855d0]
e6c70: lea      esi, [esi + eax*4]
e6c73: shl      ebx, 5
e6c76: add      ebx, 0x1855ec
e6c7c: mov      dword ptr [esi], ebx
e6c7e: imul     eax, dword ptr [0x1850b0]
e6c85: add      eax, dword ptr [0x2dbc28]
e6c8b: mov      dword ptr [0x2dbc18], eax
e6c90: mov      dword ptr [ebx], eax
e6c92: mov      eax, dword ptr [0x2dbc18]
e6c97: mov      ecx, dword ptr [ebx + 8]
e6c9a: mov      edx, dword ptr [ebx + 4]
e6c9d: push     eax
e6c9e: push     ecx
e6c9f: push     edx
e6ca0: call     dword ptr [0x1855dc]
e6ca6: add      esp, 0xc
e6ca9: test     al, al
e6cab: je       0xe6cb5
e6cad: popal    
e6cae: mov      ebx, dword ptr [0x2dbc18]
e6cb4: ret      
e6cb5: popal    
e6cb6: sub      ebx, ebx
e6cb8: ret      
e6cb9: sub      eax, eax
e6cbb: mov      esi, dword ptr [0x1855d0]
e6cc1: mov      ebx, dword ptr [0x1855e4]
e6cc7: mov      edx, dword ptr [0x2dbc24]
e6ccd: mov      edi, dword ptr [esi]
e6ccf: add      esi, 4
e6cd2: test     edi, edi
e6cd4: je       0xe6cdc
e6cd6: cmp      dword ptr [edi + 0xc], ebx
e6cd9: jle      0xe6cdc
e6cdb: inc      eax
e6cdc: dec      edx
e6cdd: jne      0xe6ccd
e6cdf: ret      
e6ce0: cmp      eax, dword ptr [0x2dbc24]
e6ce6: jae      0xe6d0b
e6ce8: mov      ebx, dword ptr [0x1855d0]
e6cee: mov      edi, dword ptr [ebx + eax*4]
e6cf1: test     edi, edi
e6cf3: je       0xe6d0b
e6cf5: mov      ebx, dword ptr [0x1855e4]
e6cfb: cmp      dword ptr [edi + 0xc], ebx
e6cfe: jle      0xe6d0b
e6d00: lea      eax, [edi + 0x13]
e6d03: mov      ebx, dword ptr [edi]
e6d05: mov      dword ptr [ecx], eax
e6d07: mov      dword ptr [edx], ebx
e6d09: jmp      0xe6d14
e6d0b: mov      eax, 0
e6d10: mov      dword ptr [ecx], eax
e6d12: mov      dword ptr [edx], eax
e6d14: ret      
e6d15: add      byte ptr [eax], al
e6d17: add      byte ptr [eax], al
e6d19: add      byte ptr [eax], al
e6d1b: add      byte ptr [eax], al
e6d1d: add      byte ptr [eax], al
e6d1f: add      bh, al
e6d21: add      eax, 0x18a284
e6d26: aas      
e6d27: jo       0xe6d37
e6d29: add      bl, ch
e6d2b: or       al, 0xc7
e6d2d: add      eax, 0x18a284
e6d32: bound    ebp, qword ptr [edi + 0xe]
e6d35: add      bl, ch
e6d37: add      byte ptr [eax - 0x7f], ah
e6d3a: push     esi
e6d3c: dec      ecx
e6d3d: push     ebx
e6d3e: dec      esi
e6d3f: jne      0xe6e41
e6d45: mov      dword ptr [0x2dbc2c], edi
e6d4b: cmp      eax, dword ptr [0x18a288]
e6d51: je       0xe6d67
e6d53: mov      dword ptr [0x18a288], eax
e6d58: call     0xe834e
e6d5d: call     0xe7c6a
e6d62: call     0xe834f
e6d67: add      eax, eax
e6d69: mov      dword ptr [0x18a28c], eax
e6d6e: add      eax, eax
e6d70: mov      dword ptr [0x18a290], eax
e6d75: sub      eax, eax
e6d77: mov      ax, word ptr [esi + 4]
e6d7b: sar      eax, 4
e6d7e: mov      dword ptr [0x2dbc38], eax
e6d83: sub      eax, eax
e6d85: mov      ax, word ptr [esi + 6]
e6d89: sar      eax, 4
e6d8c: mov      dword ptr [0x2dbc3c], eax
e6d91: sub      eax, eax
e6d93: mov      al, byte ptr [esi + 8]
e6d96: cmp      dword ptr [0x18a32c], eax
e6d9c: je       0xe6dc5
e6d9e: mov      dword ptr [0x18a32c], eax
e6da3: pushal   
e6da4: mov      esi, 0x18a330
e6da9: mov      edi, 0x2dd0f0
e6dae: push     eax
e6daf: call     0xe76b1
e6db4: pop      eax
e6db5: mov      esi, 0x18a370
e6dba: mov      edi, 0x2dd2f0
e6dbf: call     0xe76b1
e6dc4: popal    
e6dc5: sub      eax, eax
e6dc7: mov      al, byte ptr [esi + 9]
e6dca: mov      eax, dword ptr [eax*4 + 0x18a27c]
e6dd1: mov      dword ptr [0x18a294], eax
e6dd6: add      esi, 0xa
e6dd9: mov      ebp, dword ptr [esi]
e6ddb: mov      ch, 0x20
e6ddd: rol      ebp, 0x10
e6de0: add      esi, 4
e6de3: mov      edi, 0x2dcef8
e6de8: call     0xe7410
e6ded: pushal   
e6dee: mov      ebx, 8
e6df3: mov      ecx, 0x2dcbf0
e6df8: mov      edx, 0x2dccf0
e6dfd: mov      ebp, 0x2dcdf4
e6e02: mov      esi, 0x2dcef8
e6e07: call     0xe74f1
e6e0c: popal    
e6e0d: je       0xe6e41
e6e0f: mov      edi, 0x2dcb6c
e6e14: call     0xe7410
e6e19: pushal   
e6e1a: mov      ebx, 8
e6e1f: mov      ecx, 0x2dc864
e6e24: mov      edx, 0x2dc964
e6e29: mov      ebp, 0x2dca68
e6e2e: mov      esi, 0x2dcb6c
e6e33: call     0xe74f1
e6e38: popal    
e6e39: je       0xe6e41
e6e3b: call     dword ptr [0x18a294]
e6e41: popal    
e6e42: ret      
e6e43: mov      eax, dword ptr [0x2dbc38]
e6e48: mov      ebx, dword ptr [0x18a28c]
e6e4e: shl      ebx, 4
e6e51: shl      eax, 4
e6e54: sub      ebx, eax
e6e56: sub      ebx, eax
e6e58: mov      dword ptr [0x2dbc40], ebx
e6e5e: mov      eax, dword ptr [0x2dbc3c]
e6e63: mov      dword ptr [0x2dbc34], eax
e6e68: mov      eax, dword ptr [0x2dbc38]
e6e6d: mov      dword ptr [0x2dbc30], eax
e6e72: mov      edi, 0x2dbc64
e6e77: mov      eax, dword ptr [0x2dbc4c]
e6e7c: call     0xe7296
e6e81: mov      dword ptr [0x2dbc4c], eax
e6e86: mov      edi, 0x2dbd64
e6e8b: mov      eax, dword ptr [0x2dbc50]
e6e90: call     0xe7296
e6e95: mov      dword ptr [0x2dbc50], eax
e6e9a: mov      edi, 0x2dbe64
e6e9f: mov      eax, dword ptr [0x2dbc54]
e6ea4: call     0xe711c
e6ea9: mov      dword ptr [0x2dbc54], eax
e6eae: mov      edi, 0x2dbf64
e6eb3: mov      eax, dword ptr [0x2dbc58]
e6eb8: call     0xe711c
e6ebd: mov      dword ptr [0x2dbc58], eax
e6ec2: mov      edi, 0x2dc064
e6ec7: mov      eax, dword ptr [0x2dbc5c]
e6ecc: call     0xe711c
e6ed1: mov      dword ptr [0x2dbc5c], eax
e6ed6: mov      edi, 0x2dc164
e6edb: mov      eax, dword ptr [0x2dbc60]
e6ee0: call     0xe711c
e6ee5: mov      dword ptr [0x2dbc60], eax
e6eea: push     ebp
e6eeb: push     ecx
e6eec: push     esi
e6eed: mov      esi, 0x2dbc64
e6ef2: call     0xe7719
e6ef7: mov      esi, 0x2dbd64
e6efc: call     0xe7719
e6f01: mov      esi, 0x2dbe64
e6f06: call     0xe7719
e6f0b: mov      esi, 0x2dbf64
e6f10: call     0xe7719
e6f15: mov      esi, 0x2dc064
e6f1a: call     0xe7719
e6f1f: mov      esi, 0x2dc164
e6f24: call     0xe7719
e6f29: mov      edi, dword ptr [0x2dbc2c]
e6f2f: call     0xe79cd
e6f34: pop      esi
e6f35: pop      ecx
e6f36: pop      ebp
e6f37: add      dword ptr [0x2dbc2c], 0x20
e6f3e: dec      dword ptr [0x2dbc30]
e6f44: jne      0xe6e72
e6f4a: mov      eax, dword ptr [0x2dbc40]
e6f4f: add      dword ptr [0x2dbc2c], eax
e6f55: dec      dword ptr [0x2dbc34]
e6f5b: jne      0xe6e68
e6f61: ret      
e6f62: mov      eax, dword ptr [0x2dbc38]
e6f67: mov      ebx, dword ptr [0x2dbc3c]
e6f6d: add      dword ptr [0x2dbc38], eax
e6f73: add      dword ptr [0x2dbc3c], ebx
e6f79: mov      eax, dword ptr [0x2dbc38]
e6f7e: mov      ebx, dword ptr [0x18a28c]
e6f84: shl      eax, 3
e6f87: shl      ebx, 3
e6f8a: sub      ebx, eax
e6f8c: sub      ebx, eax
e6f8e: mov      dword ptr [0x2dbc40], ebx
e6f94: mov      eax, dword ptr [0x2dbc3c]
e6f99: mov      dword ptr [0x2dbc34], eax
e6f9e: mov      eax, dword ptr [0x2dbc38]
e6fa3: mov      dword ptr [0x2dbc30], eax
e6fa8: mov      edi, 0x2dbc64
e6fad: mov      eax, dword ptr [0x2dbc4c]
e6fb2: call     0xe7296
e6fb7: mov      dword ptr [0x2dbc4c], eax
e6fbc: mov      edi, 0x2dbd64
e6fc1: mov      eax, dword ptr [0x2dbc50]
e6fc6: call     0xe7296
e6fcb: mov      dword ptr [0x2dbc50], eax
e6fd0: mov      edi, 0x2dbe64
e6fd5: mov      eax, dword ptr [0x2dbc54]
e6fda: call     0xe711c
e6fdf: mov      dword ptr [0x2dbc54], eax
e6fe4: push     ebp
e6fe5: push     ecx
e6fe6: push     esi
e6fe7: mov      esi, 0x2dbc64
e6fec: call     0xe7719
e6ff1: mov      esi, 0x2dbd64
e6ff6: call     0xe7719
e6ffb: mov      esi, 0x2dbe64
e7000: call     0xe7719
e7005: mov      esi, 0x2dc264
e700a: mov      edi, dword ptr [0x2dbc2c]
e7010: call     0xe7c8f
e7015: pop      esi
e7016: pop      ecx
e7017: pop      ebp
e7018: add      dword ptr [0x2dbc2c], 0x10
e701f: dec      dword ptr [0x2dbc30]
e7025: jne      0xe6fa8
e7027: mov      eax, dword ptr [0x2dbc40]
e702c: add      dword ptr [0x2dbc2c], eax
e7032: dec      dword ptr [0x2dbc34]
e7038: jne      0xe6f9e
e703e: ret      
e703f: mov      eax, dword ptr [0x2dbc38]
e7044: mov      ebx, dword ptr [0x2dbc3c]
e704a: add      dword ptr [0x2dbc38], eax
e7050: add      dword ptr [0x2dbc3c], ebx
e7056: mov      eax, dword ptr [0x2dbc38]
e705b: mov      ebx, dword ptr [0x18a28c]
e7061: shl      eax, 2
e7064: shl      ebx, 2
e7067: sub      ebx, eax
e7069: sub      ebx, eax
e706b: mov      dword ptr [0x2dbc40], ebx
e7071: mov      eax, dword ptr [0x2dbc3c]
e7076: mov      dword ptr [0x2dbc34], eax
e707b: mov      eax, dword ptr [0x2dbc38]
e7080: mov      dword ptr [0x2dbc30], eax
e7085: mov      edi, 0x2dbc64
e708a: mov      eax, dword ptr [0x2dbc4c]
e708f: call     0xe7296
e7094: mov      dword ptr [0x2dbc4c], eax
e7099: mov      edi, 0x2dbd64
e709e: mov      eax, dword ptr [0x2dbc50]
e70a3: call     0xe7296
e70a8: mov      dword ptr [0x2dbc50], eax
e70ad: mov      edi, 0x2dbe64
e70b2: mov      eax, dword ptr [0x2dbc54]
e70b7: call     0xe711c
e70bc: mov      dword ptr [0x2dbc54], eax
e70c1: push     ebp
e70c2: push     ecx
e70c3: push     esi
e70c4: mov      esi, 0x2dbc64
e70c9: call     0xe7719
e70ce: mov      esi, 0x2dbd64
e70d3: call     0xe7719
e70d8: mov      esi, 0x2dbe64
e70dd: call     0xe7719
e70e2: mov      esi, 0x2dc264
e70e7: mov      edi, dword ptr [0x2dbc2c]
e70ed: call     0xe7f0e
e70f2: pop      esi
e70f3: pop      ecx
e70f4: pop      ebp
e70f5: add      dword ptr [0x2dbc2c], 8
e70fc: dec      dword ptr [0x2dbc30]
e7102: jne      0xe7085
e7104: mov      eax, dword ptr [0x2dbc40]
e7109: add      dword ptr [0x2dbc2c], eax
e710f: dec      dword ptr [0x2dbc34]
e7115: jne      0xe707b
e711b: ret      
e711c: push     eax
e711d: mov      edx, 0x2dd0f0
e7122: cmp      ch, 6
e7125: jge      0xe7139
e7127: mov      cl, ch
e7129: mov      bx, word ptr [esi]
e712c: shl      ebx, 0x10
e712f: add      esi, 2
e7132: shr      ebx, cl
e7134: or       ebp, ebx
e7136: add      ch, 0x10
e7139: mov      eax, ebp
e713b: sub      ch, 6
e713e: shl      ebp, 6
e7141: shr      eax, 0x1a
e7144: lea      ebx, [edx + eax*8 + 8]
e7148: mov      dword ptr [0x2dbc44], ebx
e714e: cmp      ch, 0xc
e7151: jge      0xe7165
e7153: mov      cl, ch
e7155: mov      bx, word ptr [esi]
e7158: shl      ebx, 0x10
e715b: add      esi, 2
e715e: shr      ebx, cl
e7160: or       ebp, ebx
e7162: add      ch, 0x10
e7165: mov      eax, ebp
e7167: sub      ch, 0xc
e716a: shl      ebp, 0xc
e716d: shr      eax, 0x14
e7170: sub      eax, 0x800
e7175: add      edx, 8
e7178: mov      dword ptr [edi], eax
e717a: cmp      edx, dword ptr [0x2dbc44]
e7180: je       0xe727d
e7186: cmp      ch, 8
e7189: jge      0xe719d
e718b: mov      cl, ch
e718d: mov      bx, word ptr [esi]
e7190: shl      ebx, 0x10
e7193: add      esi, 2
e7196: shr      ebx, cl
e7198: or       ebp, ebx
e719a: add      ch, 0x10
e719d: sub      eax, eax
e719f: mov      ebx, ebp
e71a1: shr      ebx, 0x18
e71a4: mov      al, byte ptr [ebx + 0x2dc864]
e71aa: cmp      eax, 0x74
e71ad: jg       0xe71d9
e71af: mov      cl, byte ptr [eax + 0x2dcb6c]
e71b5: shl      ebp, cl
e71b7: sub      ch, cl
e71b9: sub      eax, 0x3a
e71bc: je       0xe71c4
e71be: imul     eax, dword ptr [edx]
e71c1: sar      eax, 0xe
e71c4: add      edi, dword ptr [edx + 4]
e71c7: add      edx, 8
e71ca: mov      dword ptr [edi], eax
e71cc: cmp      edx, dword ptr [0x2dbc44]
e71d2: jne      0xe7186
e71d4: jmp      0xe727d
e71d9: cmp      eax, 0x81
e71de: jge      0xe722e
e71e0: mov      cl, byte ptr [eax + 0x2dcb6c]
e71e6: shl      ebp, cl
e71e8: sub      ch, cl
e71ea: sub      eax, 0x74
e71ed: cmp      ch, al
e71ef: jge      0xe7203
e71f1: mov      cl, ch
e71f3: mov      bx, word ptr [esi]
e71f6: shl      ebx, 0x10
e71f9: add      esi, 2
e71fc: shr      ebx, cl
e71fe: or       ebp, ebx
e7200: add      ch, 0x10
e7203: mov      cl, al
e7205: mov      eax, ebp
e7207: shl      ebp, cl
e7209: sub      ch, cl
e720b: neg      cl
e720d: add      cl, 0x20
e7210: sar      eax, cl
e7212: imul     eax, dword ptr [edx]
e7215: add      edi, dword ptr [edx + 4]
e7218: add      edx, 8
e721b: sar      eax, 0xe
e721e: cmp      edx, dword ptr [0x2dbc44]
e7224: mov      dword ptr [edi], eax
e7226: jne      0xe7186
e722c: jmp      0xe727d
e722e: sub      ch, 8
e7231: shl      ebp, 8
e7234: cmp      ch, 8
e7237: jge      0xe724b
e7239: mov      cl, ch
e723b: mov      bx, word ptr [esi]
e723e: shl      ebx, 0x10
e7241: add      esi, 2
e7244: shr      ebx, cl
e7246: or       ebp, ebx
e7248: add      ch, 0x10
e724b: dec      ch
e724d: add      ebp, ebp
e724f: jae      0xe7260
e7251: mov      al, byte ptr [eax + 0x2dc9e7]
e7257: cmp      eax, 0x81
e725c: jl       0xe726f
e725e: jmp      0xe724b
e7260: mov      al, byte ptr [eax + 0x2dc8e3]
e7266: cmp      eax, 0x81
e726b: jl       0xe726f
e726d: jmp      0xe724b
e726f: cmp      eax, 0x74
e7272: jle      0xe71b9
e7278: jmp      0xe71ea
e727d: pop      eax
e727e: cmp      edx, eax
e7280: jge      0xe7290
e7282: sub      ebx, ebx
e7284: add      edi, dword ptr [edx + 4]
e7287: add      edx, 8
e728a: mov      dword ptr [edi], ebx
e728c: cmp      edx, eax
e728e: jne      0xe7284
e7290: mov      eax, dword ptr [0x2dbc44]
e7295: ret      
e7296: push     eax
e7297: mov      edx, 0x2dd2f0
e729c: cmp      ch, 6
e729f: jge      0xe72b3
e72a1: mov      cl, ch
e72a3: mov      bx, word ptr [esi]
e72a6: shl      ebx, 0x10
e72a9: add      esi, 2
e72ac: shr      ebx, cl
e72ae: or       ebp, ebx
e72b0: add      ch, 0x10
e72b3: mov      eax, ebp
e72b5: sub      ch, 6
e72b8: shl      ebp, 6
e72bb: shr      eax, 0x1a
e72be: lea      ebx, [edx + eax*8 + 8]
e72c2: mov      dword ptr [0x2dbc48], ebx
e72c8: cmp      ch, 0xc
e72cb: jge      0xe72df
e72cd: mov      cl, ch
e72cf: mov      bx, word ptr [esi]
e72d2: shl      ebx, 0x10
e72d5: add      esi, 2
e72d8: shr      ebx, cl
e72da: or       ebp, ebx
e72dc: add      ch, 0x10
e72df: mov      eax, ebp
e72e1: sub      ch, 0xc
e72e4: shl      ebp, 0xc
e72e7: shr      eax, 0x14
e72ea: sub      eax, 0x800
e72ef: add      edx, 8
e72f2: mov      dword ptr [edi], eax
e72f4: cmp      edx, dword ptr [0x2dbc48]
e72fa: je       0xe73f7
e7300: cmp      ch, 8
e7303: jge      0xe7317
e7305: mov      cl, ch
e7307: mov      bx, word ptr [esi]
e730a: shl      ebx, 0x10
e730d: add      esi, 2
e7310: shr      ebx, cl
e7312: or       ebp, ebx
e7314: add      ch, 0x10
e7317: sub      eax, eax
e7319: mov      ebx, ebp
e731b: shr      ebx, 0x18
e731e: mov      al, byte ptr [ebx + 0x2dcbf0]
e7324: cmp      eax, 0x74
e7327: jg       0xe7353
e7329: mov      cl, byte ptr [eax + 0x2dcef8]
e732f: shl      ebp, cl
e7331: sub      ch, cl
e7333: sub      eax, 0x3a
e7336: je       0xe733e
e7338: imul     eax, dword ptr [edx]
e733b: sar      eax, 0xe
e733e: add      edi, dword ptr [edx + 4]
e7341: add      edx, 8
e7344: mov      dword ptr [edi], eax
e7346: cmp      edx, dword ptr [0x2dbc48]
e734c: jne      0xe7300
e734e: jmp      0xe73f7
e7353: cmp      eax, 0x81
e7358: jge      0xe73a8
e735a: mov      cl, byte ptr [eax + 0x2dcef8]
e7360: shl      ebp, cl
e7362: sub      ch, cl
e7364: sub      eax, 0x74
e7367: cmp      ch, al
e7369: jge      0xe737d
e736b: mov      cl, ch
e736d: mov      bx, word ptr [esi]
e7370: shl      ebx, 0x10
e7373: add      esi, 2
e7376: shr      ebx, cl
e7378: or       ebp, ebx
e737a: add      ch, 0x10
e737d: mov      cl, al
e737f: mov      eax, ebp
e7381: shl      ebp, cl
e7383: sub      ch, cl
e7385: neg      cl
e7387: add      cl, 0x20
e738a: sar      eax, cl
e738c: imul     eax, dword ptr [edx]
e738f: add      edi, dword ptr [edx + 4]
e7392: add      edx, 8
e7395: sar      eax, 0xe
e7398: cmp      edx, dword ptr [0x2dbc48]
e739e: mov      dword ptr [edi], eax
e73a0: jne      0xe7300
e73a6: jmp      0xe73f7
e73a8: sub      ch, 8
e73ab: shl      ebp, 8
e73ae: cmp      ch, 8
e73b1: jge      0xe73c5
e73b3: mov      cl, ch
e73b5: mov      bx, word ptr [esi]
e73b8: shl      ebx, 0x10
e73bb: add      esi, 2
e73be: shr      ebx, cl
e73c0: or       ebp, ebx
e73c2: add      ch, 0x10
e73c5: dec      ch
e73c7: add      ebp, ebp
e73c9: jae      0xe73da
e73cb: mov      al, byte ptr [eax + 0x2dcd73]
e73d1: cmp      eax, 0x81
e73d6: jl       0xe73e9
e73d8: jmp      0xe73c5
e73da: mov      al, byte ptr [eax + 0x2dcc6f]
e73e0: cmp      eax, 0x81
e73e5: jl       0xe73e9
e73e7: jmp      0xe73c5
e73e9: cmp      eax, 0x74
e73ec: jle      0xe7333
e73f2: jmp      0xe7364
e73f7: pop      eax
e73f8: cmp      edx, eax
e73fa: jge      0xe740a
e73fc: sub      ebx, ebx
e73fe: add      edi, dword ptr [edx + 4]
e7401: add      edx, 8
e7404: mov      dword ptr [edi], ebx
e7406: cmp      edx, eax
e7408: jne      0xe73fe
e740a: mov      eax, dword ptr [0x2dbc48]
e740f: ret      
e7410: cmp      ch, 0xc
e7413: jge      0xe7427
e7415: mov      cl, ch
e7417: mov      bx, word ptr [esi]
e741a: shl      ebx, 0x10
e741d: add      esi, 2
e7420: shr      ebx, cl
e7422: or       ebp, ebx
e7424: add      ch, 0x10
e7427: mov      eax, ebp
e7429: sub      ch, 0xc
e742c: shl      ebp, 0xc
e742f: shr      eax, 0x14
e7432: push     eax
e7433: mov      edx, eax
e7435: sub      dh, dh
e7437: cmp      ch, 8
e743a: jge      0xe744e
e743c: mov      cl, ch
e743e: mov      bx, word ptr [esi]
e7441: shl      ebx, 0x10
e7444: add      esi, 2
e7447: shr      ebx, cl
e7449: or       ebp, ebx
e744b: add      ch, 0x10
e744e: sub      eax, eax
e7450: mov      ebx, ebp
e7452: shr      ebx, 0x18
e7455: mov      al, byte ptr [ebx + 0x2dcf94]
e745b: mov      cl, byte ptr [eax + 0x2dd0dc]
e7461: shl      ebp, cl
e7463: sub      ch, cl
e7465: cmp      al, 0x11
e7467: jge      0xe747b
e7469: cmp      al, 0x10
e746b: je       0xe74ba
e746d: add      dh, al
e746f: and      dh, 0xf
e7472: mov      byte ptr [edi], dh
e7474: inc      edi
e7475: dec      dl
e7477: jne      0xe7437
e7479: jmp      0xe74ef
e747b: sub      ch, 8
e747e: shl      ebp, 8
e7481: cmp      ch, 8
e7484: jge      0xe7498
e7486: mov      cl, ch
e7488: mov      bx, word ptr [esi]
e748b: shl      ebx, 0x10
e748e: add      esi, 2
e7491: shr      ebx, cl
e7493: or       ebp, ebx
e7495: add      ch, 0x10
e7498: dec      ch
e749a: add      ebp, ebp
e749c: jae      0xe74ab
e749e: mov      al, byte ptr [eax + 0x2dd0a7]
e74a4: cmp      eax, 0x11
e74a7: jl       0xe74b8
e74a9: jmp      0xe7498
e74ab: mov      al, byte ptr [eax + 0x2dd083]
e74b1: cmp      eax, 0x11
e74b4: jl       0xe74b8
e74b6: jmp      0xe7498
e74b8: jmp      0xe7465
e74ba: cmp      ch, 5
e74bd: jge      0xe74d1
e74bf: mov      cl, ch
e74c1: mov      bx, word ptr [esi]
e74c4: shl      ebx, 0x10
e74c7: add      esi, 2
e74ca: shr      ebx, cl
e74cc: or       ebp, ebx
e74ce: add      ch, 0x10
e74d1: mov      eax, ebp
e74d3: sub      ch, 5
e74d6: shl      ebp, 5
e74d9: shr      eax, 0x1b
e74dc: sub      dl, al
e74de: sub      ah, ah
e74e0: mov      byte ptr [edi], ah
e74e2: inc      edi
e74e3: dec      al
e74e5: jne      0xe74e0
e74e7: test     dl, dl
e74e9: jne      0xe7437
e74ef: pop      eax
e74f0: ret      
e74f1: sub      esp, 0xc0
e74f7: mov      dword ptr [0x2dcf7c], eax
e74fc: mov      dword ptr [0x2dcf8c], ebx
e7502: mov      dword ptr [0x2dcf80], ecx
e7508: sub      edx, eax
e750a: mov      dword ptr [0x2dcf84], edx
e7510: sub      ebp, eax
e7512: mov      dword ptr [0x2dcf88], ebp
e7518: lea      edi, [esp]
e751b: sub      eax, eax
e751d: mov      ecx, 0x10
e7522: rep stosd dword ptr es:[edi], eax
e7524: mov      ecx, dword ptr [0x2dcf7c]
e752a: lea      edi, [esp]
e752d: sub      eax, eax
e752f: mov      al, byte ptr [esi]
e7531: cmp      al, 0xf
e7533: jg       0xe7671
e7539: test     al, al
e753b: je       0xe7540
e753d: inc      dword ptr [edi + eax*4]
e7540: inc      esi
e7541: dec      ecx
e7542: jne      0xe752f
e7544: sub      esi, dword ptr [0x2dcf7c]
e754a: lea      edi, [esp + 0x44]
e754e: lea      ebx, [esp]
e7551: mov      ecx, 0xf
e7556: sub      eax, eax
e7558: add      eax, dword ptr [ebx]
e755a: add      ebx, 4
e755d: add      eax, eax
e755f: mov      dword ptr [edi], eax
e7561: add      edi, 4
e7564: dec      ecx
e7565: jne      0xe7558
e7567: sub      eax, eax
e7569: mov      edi, dword ptr [0x2dcf84]
e756f: mov      ecx, dword ptr [0x2dcf7c]
e7575: sar      ecx, 1
e7577: rep stosd dword ptr es:[edi], eax
e7579: adc      ecx, eax
e757b: rep stosw word ptr es:[edi], ax
e757e: stosb    byte ptr es:[edi], al
e757f: mov      edi, dword ptr [0x2dcf88]
e7585: mov      ecx, dword ptr [0x2dcf7c]
e758b: sar      ecx, 1
e758d: rep stosd dword ptr es:[edi], eax
e758f: adc      ecx, eax
e7591: rep stosw word ptr es:[edi], ax
e7594: stosb    byte ptr es:[edi], al
e7595: mov      ecx, dword ptr [0x2dcf7c]
e759b: mov      dword ptr [0x2dcf90], ecx
e75a1: sub      edx, edx
e75a3: sub      ebx, ebx
e75a5: or       bl, byte ptr [esi]
e75a7: je       0xe7659
e75ad: cmp      ebx, dword ptr [0x2dcf8c]
e75b3: jg       0xe75f0
e75b5: mov      edi, dword ptr [esp + ebx*4 + 0x40]
e75b9: inc      dword ptr [esp + ebx*4 + 0x40]
e75bd: mov      ecx, dword ptr [0x2dcf8c]
e75c3: sub      ecx, ebx
e75c5: shl      edi, cl
e75c7: mov      eax, 1
e75cc: shl      eax, cl
e75ce: mov      ecx, eax
e75d0: add      edi, dword ptr [0x2dcf80]
e75d6: mov      eax, edx
e75d8: mov      ah, al
e75da: test     edi, 1
e75e0: je       0xe75e6
e75e2: stosb    byte ptr es:[edi], al
e75e3: dec      ecx
e75e4: jle      0xe75ee
e75e6: sar      ecx, 1
e75e8: rep stosw word ptr es:[edi], ax
e75eb: jae      0xe75ee
e75ed: stosb    byte ptr es:[edi], al
e75ee: jmp      0xe7659
e75f0: mov      eax, dword ptr [esp + ebx*4 + 0x40]
e75f4: inc      dword ptr [esp + ebx*4 + 0x40]
e75f8: mov      ecx, ebx
e75fa: sub      ecx, dword ptr [0x2dcf8c]
e7600: ror      eax, cl
e7602: mov      ebp, ecx
e7604: mov      edi, eax
e7606: and      edi, 0xffff
e760c: add      edi, dword ptr [0x2dcf80]
e7612: test     ebp, ebp
e7614: je       0xe7657
e7616: mov      ecx, dword ptr [0x2dcf90]
e761c: cmp      byte ptr [edi], 0
e761f: jne      0xe7638
e7621: mov      ebx, dword ptr [0x2dcf84]
e7627: mov      byte ptr [ebx + ecx], 0
e762b: mov      ebx, dword ptr [0x2dcf88]
e7631: mov      byte ptr [ebx + ecx], 0
e7635: mov      byte ptr [edi], cl
e7637: inc      ecx
e7638: sub      ebx, ebx
e763a: mov      bl, byte ptr [edi]
e763c: mov      edi, dword ptr [0x2dcf88]
e7642: add      eax, eax
e7644: jb       0xe764c
e7646: mov      edi, dword ptr [0x2dcf84]
e764c: add      edi, ebx
e764e: dec      ebp
e764f: jne      0xe761c
e7651: mov      dword ptr [0x2dcf90], ecx
e7657: mov      byte ptr [edi], dl
e7659: inc      edx
e765a: inc      esi
e765b: cmp      edx, dword ptr [0x2dcf7c]
e7661: jne      0xe75a3
e7667: add      esp, 0xc0
e766d: or       eax, 0xffffffff
e7670: ret      
e7671: add      esp, 0xc0
e7677: sub      eax, eax
e7679: ret      
e767a: pushal   
e767b: mov      esi, 0x18a298
e7680: mov      edi, 0x2dd0dc
e7685: mov      ecx, 0x11
e768a: rep movsb byte ptr es:[edi], byte ptr [esi]
e768c: mov      eax, 0x11
e7691: mov      ebx, 8
e7696: mov      ecx, 0x2dcf94
e769b: mov      edx, 0x2dd094
e76a0: mov      ebp, 0x2dd0b8
e76a5: mov      esi, 0x2dd0dc
e76aa: call     0xe74f1
e76af: popal    
e76b0: ret      
e76b1: pushal   
e76b2: cmp      eax, 0x32
e76b5: jg       0xe76cd
e76b7: test     eax, eax
e76b9: jg       0xe76c0
e76bb: mov      eax, 1
e76c0: mov      ecx, eax
e76c2: mov      eax, 0x1388
e76c7: sub      edx, edx
e76c9: idiv     ecx
e76cb: jmp      0xe76d4
e76cd: neg      eax
e76cf: add      eax, 0x64
e76d2: add      eax, eax
e76d4: mov      ebp, eax
e76d6: sub      ecx, ecx
e76d8: sub      eax, eax
e76da: mov      al, byte ptr [esi]
e76dc: inc      esi
e76dd: imul     ebp
e76df: add      eax, 0x32
e76e2: mov      ebx, 0x64
e76e7: idiv     ebx
e76e9: test     eax, eax
e76eb: jg       0xe76f2
e76ed: mov      eax, 1
e76f2: cmp      eax, 0xff
e76f7: jle      0xe76fe
e76f9: mov      eax, 0xff
e76fe: sub      edx, edx
e7700: mov      dl, byte ptr [ecx + 0x18a2ac]
e7706: imul     eax, dword ptr [ecx*4 + 0x18a3b0]
e770e: mov      dword ptr [edi + edx*8], eax
e7711: inc      ecx
e7712: cmp      ecx, 0x40
e7715: jne      0xe76d8
e7717: popal    
e7718: ret      
e7719: lea      edi, [esi + 0x20]
e771c: mov      dword ptr [0x2dd4f0], edi
e7722: mov      eax, dword ptr [esi + 0x20]
e7725: or       eax, dword ptr [esi + 0x40]
e7728: jne      0xe7791
e772a: or       eax, dword ptr [esi + 0x60]
e772d: jne      0xe7791
e772f: or       eax, dword ptr [esi + 0x80]
e7735: jne      0xe7791
e7737: or       eax, dword ptr [esi + 0xa0]
e773d: jne      0xe7791
e773f: or       eax, dword ptr [esi + 0xc0]
e7745: jne      0xe7791
e7747: or       eax, dword ptr [esi + 0xe0]
e774d: jne      0xe7791
e774f: mov      ebx, dword ptr [esi]
e7751: mov      dword ptr [esi + 0x600], ebx
e7757: mov      dword ptr [esi + 0x620], ebx
e775d: mov      dword ptr [esi + 0x640], ebx
e7763: mov      dword ptr [esi + 0x660], ebx
e7769: mov      dword ptr [esi + 0x680], ebx
e776f: mov      dword ptr [esi + 0x6a0], ebx
e7775: mov      dword ptr [esi + 0x6c0], ebx
e777b: mov      dword ptr [esi + 0x6e0], ebx
e7781: add      esi, 4
e7784: cmp      esi, dword ptr [0x2dd4f0]
e778a: jne      0xe7722
e778c: jmp      0xe78ac
e7791: mov      ebx, dword ptr [esi]
e7793: mov      eax, dword ptr [esi + 0x40]
e7796: mov      ebp, dword ptr [esi + 0x80]
e779c: mov      edx, dword ptr [esi + 0xc0]
e77a2: lea      ecx, [ebx + ebp]
e77a5: sub      ebx, ebp
e77a7: lea      ebp, [eax + edx]
e77aa: sub      eax, edx
e77ac: imul     eax, eax, 0x16a
e77b2: sar      eax, 8
e77b5: sub      eax, ebp
e77b7: lea      edx, [ecx + ebp]
e77ba: sub      ecx, ebp
e77bc: lea      ebp, [ebx + eax]
e77bf: sub      ebx, eax
e77c1: mov      dword ptr [0x2dd4f4], edx
e77c7: mov      dword ptr [0x2dd4f8], ebp
e77cd: mov      dword ptr [0x2dd4fc], ebx
e77d3: mov      dword ptr [0x2dd500], ecx
e77d9: mov      ebx, dword ptr [esi + 0x20]
e77dc: mov      eax, dword ptr [esi + 0x60]
e77df: mov      ebp, dword ptr [esi + 0xa0]
e77e5: mov      ecx, dword ptr [esi + 0xe0]
e77eb: lea      edx, [ebp + eax]
e77ef: sub      ebp, eax
e77f1: lea      eax, [ebx + ecx]
e77f4: sub      ebx, ecx
e77f6: lea      ecx, [eax + edx]
e77f9: sub      eax, edx
e77fb: imul     eax, eax, 0x16a
e7801: sar      eax, 8
e7804: lea      edi, [ebp + ebx]
e7808: imul     edi, edi, 0x1d9
e780e: sar      edi, 8
e7811: imul     ebx, ebx, 0x115
e7817: sar      ebx, 8
e781a: sub      ebx, edi
e781c: imul     ebp, ebp, 0xfffffd63
e7822: sar      ebp, 8
e7825: add      ebp, edi
e7827: sub      ebp, ecx
e7829: sub      eax, ebp
e782b: add      ebx, eax
e782d: mov      edi, dword ptr [0x2dd4f4]
e7833: mov      edx, dword ptr [0x2dd4f4]
e7839: add      edi, ecx
e783b: sub      edx, ecx
e783d: mov      dword ptr [esi + 0x600], edi
e7843: mov      dword ptr [esi + 0x6e0], edx
e7849: mov      edi, dword ptr [0x2dd4f8]
e784f: mov      edx, dword ptr [0x2dd4f8]
e7855: add      edi, ebp
e7857: sub      edx, ebp
e7859: mov      dword ptr [esi + 0x620], edi
e785f: mov      dword ptr [esi + 0x6c0], edx
e7865: mov      edi, dword ptr [0x2dd4fc]
e786b: mov      edx, dword ptr [0x2dd4fc]
e7871: add      edi, eax
e7873: sub      edx, eax
e7875: mov      dword ptr [esi + 0x640], edi
e787b: mov      dword ptr [esi + 0x6a0], edx
e7881: mov      edi, dword ptr [0x2dd500]
e7887: mov      edx, dword ptr [0x2dd500]
e788d: add      edi, ebx
e788f: sub      edx, ebx
e7891: mov      dword ptr [esi + 0x680], edi
e7897: mov      dword ptr [esi + 0x660], edx
e789d: add      esi, 4
e78a0: cmp      esi, dword ptr [0x2dd4f0]
e78a6: jne      0xe7722
e78ac: sub      esi, 0xfffffa20
e78b2: lea      edi, [esi + 0x100]
e78b8: mov      dword ptr [0x2dd4f0], edi
e78be: mov      ebx, dword ptr [esi]
e78c0: mov      eax, dword ptr [esi + 8]
e78c3: mov      ebp, dword ptr [esi + 0x10]
e78c6: mov      edx, dword ptr [esi + 0x18]
e78c9: lea      ecx, [ebx + ebp]
e78cc: sub      ebx, ebp
e78ce: lea      ebp, [eax + edx]
e78d1: sub      eax, edx
e78d3: imul     eax, eax, 0x16a
e78d9: sar      eax, 8
e78dc: sub      eax, ebp
e78de: lea      edx, [ecx + ebp]
e78e1: sub      ecx, ebp
e78e3: lea      ebp, [ebx + eax]
e78e6: sub      ebx, eax
e78e8: mov      dword ptr [0x2dd4f4], edx
e78ee: mov      dword ptr [0x2dd4f8], ebp
e78f4: mov      dword ptr [0x2dd4fc], ebx
e78fa: mov      dword ptr [0x2dd500], ecx
e7900: mov      ebx, dword ptr [esi + 4]
e7903: mov      eax, dword ptr [esi + 0xc]
e7906: mov      ebp, dword ptr [esi + 0x14]
e7909: mov      ecx, dword ptr [esi + 0x1c]
e790c: lea      edx, [ebp + eax]
e7910: sub      ebp, eax
e7912: lea      eax, [ebx + ecx]
e7915: sub      ebx, ecx
e7917: lea      ecx, [eax + edx]
e791a: sub      eax, edx
e791c: imul     eax, eax, 0x16a
e7922: sar      eax, 8
e7925: lea      edi, [ebp + ebx]
e7929: imul     edi, edi, 0x1d9
e792f: sar      edi, 8
e7932: imul     ebx, ebx, 0x115
e7938: sar      ebx, 8
e793b: sub      ebx, edi
e793d: imul     ebp, ebp, 0xfffffd63
e7943: sar      ebp, 8
e7946: add      ebp, edi
e7948: sub      ebp, ecx
e794a: sub      eax, ebp
e794c: add      ebx, eax
e794e: mov      edi, dword ptr [0x2dd4f4]
e7954: mov      edx, dword ptr [0x2dd4f4]
e795a: add      edi, ecx
e795c: sub      edx, ecx
e795e: sar      edi, 3
e7961: sar      edx, 3
e7964: mov      dword ptr [esi], edi
e7966: mov      dword ptr [esi + 0x1c], edx
e7969: mov      edi, dword ptr [0x2dd4f8]
e796f: mov      edx, dword ptr [0x2dd4f8]
e7975: add      edi, ebp
e7977: sub      edx, ebp
e7979: sar      edi, 3
e797c: sar      edx, 3
e797f: mov      dword ptr [esi + 4], edi
e7982: mov      dword ptr [esi + 0x18], edx
e7985: mov      edi, dword ptr [0x2dd4fc]
e798b: mov      edx, dword ptr [0x2dd4fc]
e7991: add      edi, eax
e7993: sub      edx, eax
e7995: sar      edi, 3
e7998: sar      edx, 3
e799b: mov      dword ptr [esi + 8], edi
e799e: mov      dword ptr [esi + 0x14], edx
e79a1: mov      edi, dword ptr [0x2dd500]
e79a7: mov      edx, dword ptr [0x2dd500]
e79ad: add      edi, ebx
e79af: sub      edx, ebx
e79b1: sar      edi, 3
e79b4: sar      edx, 3
e79b7: mov      dword ptr [esi + 0x10], edi
e79ba: mov      dword ptr [esi + 0xc], edx
e79bd: add      esi, 0x20
e79c0: cmp      esi, dword ptr [0x2dd4f0]
e79c6: jne      0xe78be
e79cc: ret      
e79cd: mov      dword ptr [0x2dd508], edi
e79d3: mov      dword ptr [0x2dd504], 0x2dc264
e79dd: mov      esi, 0x2dc464
e79e2: mov      edi, dword ptr [0x2dd508]
e79e8: call     0xe7a2d
e79ed: mov      dword ptr [0x2dd504], 0x2dc2e4
e79f7: mov      esi, 0x2dc664
e79fc: call     0xe7a2d
e7a01: mov      dword ptr [0x2dd504], 0x2dc274
e7a0b: mov      esi, 0x2dc564
e7a10: mov      edi, dword ptr [0x2dd508]
e7a16: add      edi, 0x10
e7a19: call     0xe7a2d
e7a1e: mov      dword ptr [0x2dd504], 0x2dc2f4
e7a28: mov      esi, 0x2dc764
e7a2d: lea      eax, [esi + 0x100]
e7a33: mov      dword ptr [0x2dd50c], eax
e7a38: mov      edx, dword ptr [0x2dd504]
e7a3e: mov      ebp, dword ptr [edx + 0x100]
e7a44: mov      eax, dword ptr [edx]
e7a46: mov      ebx, dword ptr [ebp*4 + 0x2df71c]
e7a4d: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7a54: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7a5b: add      ecx, dword ptr [ebp*4 + 0x2e071c]
e7a62: mov      ebp, dword ptr [esi + 4]
e7a65: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7a6c: mov      ebp, dword ptr [eax + ebx]
e7a6f: or       ebp, dword ptr [eax + ecx]
e7a72: or       ebp, dword ptr [eax + edx]
e7a75: shl      ebp, 0x10
e7a78: mov      eax, dword ptr [esi]
e7a7a: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7a81: or       ebp, dword ptr [eax + ebx]
e7a84: or       ebp, dword ptr [eax + ecx]
e7a87: or       ebp, dword ptr [eax + edx]
e7a8a: mov      dword ptr [edi], ebp
e7a8c: mov      ebp, dword ptr [esi + 0x24]
e7a8f: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7a96: mov      ebp, dword ptr [eax + ebx]
e7a99: or       ebp, dword ptr [eax + ecx]
e7a9c: or       ebp, dword ptr [eax + edx]
e7a9f: shl      ebp, 0x10
e7aa2: mov      eax, dword ptr [esi + 0x20]
e7aa5: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7aac: or       ebp, dword ptr [eax + ebx]
e7aaf: or       ebp, dword ptr [eax + ecx]
e7ab2: or       ebp, dword ptr [eax + edx]
e7ab5: mov      dword ptr [edi + 0x200], ebp
e7abb: mov      edx, dword ptr [0x2dd504]
e7ac1: mov      ebp, dword ptr [edx + 0x104]
e7ac7: mov      eax, dword ptr [edx + 4]
e7aca: mov      ebx, dword ptr [ebp*4 + 0x2df71c]
e7ad1: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7ad8: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7adf: add      ecx, dword ptr [ebp*4 + 0x2e071c]
e7ae6: mov      ebp, dword ptr [esi + 0xc]
e7ae9: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7af0: mov      ebp, dword ptr [eax + ebx]
e7af3: or       ebp, dword ptr [eax + ecx]
e7af6: or       ebp, dword ptr [eax + edx]
e7af9: shl      ebp, 0x10
e7afc: mov      eax, dword ptr [esi + 8]
e7aff: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7b06: or       ebp, dword ptr [eax + ebx]
e7b09: or       ebp, dword ptr [eax + ecx]
e7b0c: or       ebp, dword ptr [eax + edx]
e7b0f: mov      dword ptr [edi + 4], ebp
e7b12: mov      ebp, dword ptr [esi + 0x2c]
e7b15: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7b1c: mov      ebp, dword ptr [eax + ebx]
e7b1f: or       ebp, dword ptr [eax + ecx]
e7b22: or       ebp, dword ptr [eax + edx]
e7b25: shl      ebp, 0x10
e7b28: mov      eax, dword ptr [esi + 0x28]
e7b2b: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7b32: or       ebp, dword ptr [eax + ebx]
e7b35: or       ebp, dword ptr [eax + ecx]
e7b38: or       ebp, dword ptr [eax + edx]
e7b3b: mov      dword ptr [edi + 0x204], ebp
e7b41: mov      edx, dword ptr [0x2dd504]
e7b47: mov      ebp, dword ptr [edx + 0x108]
e7b4d: mov      eax, dword ptr [edx + 8]
e7b50: mov      ebx, dword ptr [ebp*4 + 0x2df71c]
e7b57: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7b5e: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7b65: add      ecx, dword ptr [ebp*4 + 0x2e071c]
e7b6c: mov      ebp, dword ptr [esi + 0x14]
e7b6f: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7b76: mov      ebp, dword ptr [eax + ebx]
e7b79: or       ebp, dword ptr [eax + ecx]
e7b7c: or       ebp, dword ptr [eax + edx]
e7b7f: shl      ebp, 0x10
e7b82: mov      eax, dword ptr [esi + 0x10]
e7b85: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7b8c: or       ebp, dword ptr [eax + ebx]
e7b8f: or       ebp, dword ptr [eax + ecx]
e7b92: or       ebp, dword ptr [eax + edx]
e7b95: mov      dword ptr [edi + 8], ebp
e7b98: mov      ebp, dword ptr [esi + 0x34]
e7b9b: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7ba2: mov      ebp, dword ptr [eax + ebx]
e7ba5: or       ebp, dword ptr [eax + ecx]
e7ba8: or       ebp, dword ptr [eax + edx]
e7bab: shl      ebp, 0x10
e7bae: mov      eax, dword ptr [esi + 0x30]
e7bb1: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7bb8: or       ebp, dword ptr [eax + ebx]
e7bbb: or       ebp, dword ptr [eax + ecx]
e7bbe: or       ebp, dword ptr [eax + edx]
e7bc1: mov      dword ptr [edi + 0x208], ebp
e7bc7: mov      edx, dword ptr [0x2dd504]
e7bcd: mov      ebp, dword ptr [edx + 0x10c]
e7bd3: mov      eax, dword ptr [edx + 0xc]
e7bd6: mov      ebx, dword ptr [ebp*4 + 0x2df71c]
e7bdd: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7be4: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7beb: add      ecx, dword ptr [ebp*4 + 0x2e071c]
e7bf2: mov      ebp, dword ptr [esi + 0x1c]
e7bf5: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7bfc: mov      ebp, dword ptr [eax + ebx]
e7bff: or       ebp, dword ptr [eax + ecx]
e7c02: or       ebp, dword ptr [eax + edx]
e7c05: shl      ebp, 0x10
e7c08: mov      eax, dword ptr [esi + 0x18]
e7c0b: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7c12: or       ebp, dword ptr [eax + ebx]
e7c15: or       ebp, dword ptr [eax + ecx]
e7c18: or       ebp, dword ptr [eax + edx]
e7c1b: mov      dword ptr [edi + 0xc], ebp
e7c1e: mov      ebp, dword ptr [esi + 0x3c]
e7c21: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7c28: mov      ebp, dword ptr [eax + ebx]
e7c2b: or       ebp, dword ptr [eax + ecx]
e7c2e: or       ebp, dword ptr [eax + edx]
e7c31: shl      ebp, 0x10
e7c34: mov      eax, dword ptr [esi + 0x38]
e7c37: mov      eax, dword ptr [eax*4 + 0x2def1c]
e7c3e: or       ebp, dword ptr [eax + ebx]
e7c41: or       ebp, dword ptr [eax + ecx]
e7c44: or       ebp, dword ptr [eax + edx]
e7c47: mov      dword ptr [edi + 0x20c], ebp
e7c4d: add      esi, 0x40
e7c50: add      dword ptr [0x2dd504], 0x20
e7c57: add      edi, dword ptr [0x18a290]
e7c5d: cmp      esi, dword ptr [0x2dd50c]
e7c63: jne      0xe7a38
e7c69: ret      
e7c6a: push     eax
e7c6b: mov      eax, dword ptr [0x18a28c]
e7c70: mov      dword ptr [0xe7ab7], eax
e7c75: add      eax, 4
e7c78: mov      dword ptr [0xe7b3d], eax
e7c7d: add      eax, 4
e7c80: mov      dword ptr [0xe7bc3], eax
e7c85: add      eax, 4
e7c88: mov      dword ptr [0xe7c49], eax
e7c8d: pop      eax
e7c8e: ret      
e7c8f: lea      eax, [esi + 0x100]
e7c95: mov      dword ptr [0x2dd510], esi
e7c9b: mov      dword ptr [0x2dd514], eax
e7ca0: mov      esi, dword ptr [0x2dd510]
e7ca6: mov      eax, dword ptr [esi + 4]
e7ca9: mov      esi, dword ptr [esi + 0x104]
e7caf: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7cb6: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7cbd: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7cc4: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7ccb: mov      esi, dword ptr [0x2dd510]
e7cd1: mov      esi, dword ptr [esi + 0x204]
e7cd7: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7cde: mov      ebp, dword ptr [eax + ebx]
e7ce1: or       ebp, dword ptr [eax + ecx]
e7ce4: or       ebp, dword ptr [eax + edx]
e7ce7: rol      ebp, 0x10
e7cea: mov      esi, dword ptr [0x2dd510]
e7cf0: mov      eax, dword ptr [esi]
e7cf2: mov      esi, dword ptr [esi + 0x100]
e7cf8: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7cff: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7d06: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7d0d: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7d14: mov      esi, dword ptr [0x2dd510]
e7d1a: mov      esi, dword ptr [esi + 0x200]
e7d20: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7d27: or       ebp, dword ptr [eax + ebx]
e7d2a: or       ebp, dword ptr [eax + ecx]
e7d2d: or       ebp, dword ptr [eax + edx]
e7d30: mov      dword ptr [edi], ebp
e7d32: mov      esi, dword ptr [0x2dd510]
e7d38: mov      eax, dword ptr [esi + 0xc]
e7d3b: mov      esi, dword ptr [esi + 0x10c]
e7d41: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7d48: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7d4f: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7d56: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7d5d: mov      esi, dword ptr [0x2dd510]
e7d63: mov      esi, dword ptr [esi + 0x20c]
e7d69: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7d70: mov      ebp, dword ptr [eax + ebx]
e7d73: or       ebp, dword ptr [eax + ecx]
e7d76: or       ebp, dword ptr [eax + edx]
e7d79: rol      ebp, 0x10
e7d7c: mov      esi, dword ptr [0x2dd510]
e7d82: mov      eax, dword ptr [esi + 8]
e7d85: mov      esi, dword ptr [esi + 0x108]
e7d8b: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7d92: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7d99: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7da0: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7da7: mov      esi, dword ptr [0x2dd510]
e7dad: mov      esi, dword ptr [esi + 0x208]
e7db3: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7dba: or       ebp, dword ptr [eax + ebx]
e7dbd: or       ebp, dword ptr [eax + ecx]
e7dc0: or       ebp, dword ptr [eax + edx]
e7dc3: mov      dword ptr [edi + 4], ebp
e7dc6: mov      esi, dword ptr [0x2dd510]
e7dcc: mov      eax, dword ptr [esi + 0x14]
e7dcf: mov      esi, dword ptr [esi + 0x114]
e7dd5: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7ddc: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7de3: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7dea: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7df1: mov      esi, dword ptr [0x2dd510]
e7df7: mov      esi, dword ptr [esi + 0x214]
e7dfd: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7e04: mov      ebp, dword ptr [eax + ebx]
e7e07: or       ebp, dword ptr [eax + ecx]
e7e0a: or       ebp, dword ptr [eax + edx]
e7e0d: rol      ebp, 0x10
e7e10: mov      esi, dword ptr [0x2dd510]
e7e16: mov      eax, dword ptr [esi + 0x10]
e7e19: mov      esi, dword ptr [esi + 0x110]
e7e1f: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7e26: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7e2d: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7e34: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7e3b: mov      esi, dword ptr [0x2dd510]
e7e41: mov      esi, dword ptr [esi + 0x210]
e7e47: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7e4e: or       ebp, dword ptr [eax + ebx]
e7e51: or       ebp, dword ptr [eax + ecx]
e7e54: or       ebp, dword ptr [eax + edx]
e7e57: mov      dword ptr [edi + 8], ebp
e7e5a: mov      esi, dword ptr [0x2dd510]
e7e60: mov      eax, dword ptr [esi + 0x1c]
e7e63: mov      esi, dword ptr [esi + 0x11c]
e7e69: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7e70: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7e77: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7e7e: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7e85: mov      esi, dword ptr [0x2dd510]
e7e8b: mov      esi, dword ptr [esi + 0x21c]
e7e91: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7e98: mov      ebp, dword ptr [eax + ebx]
e7e9b: or       ebp, dword ptr [eax + ecx]
e7e9e: or       ebp, dword ptr [eax + edx]
e7ea1: rol      ebp, 0x10
e7ea4: mov      esi, dword ptr [0x2dd510]
e7eaa: mov      eax, dword ptr [esi + 0x18]
e7ead: mov      esi, dword ptr [esi + 0x118]
e7eb3: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7eba: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7ec1: mov      ebx, dword ptr [esi*4 + 0x2df71c]
e7ec8: add      ecx, dword ptr [esi*4 + 0x2e071c]
e7ecf: mov      esi, dword ptr [0x2dd510]
e7ed5: mov      esi, dword ptr [esi + 0x218]
e7edb: mov      eax, dword ptr [esi*4 + 0x2def1c]
e7ee2: or       ebp, dword ptr [eax + ebx]
e7ee5: or       ebp, dword ptr [eax + ecx]
e7ee8: or       ebp, dword ptr [eax + edx]
e7eeb: mov      dword ptr [edi + 0xc], ebp
e7eee: add      dword ptr [0x2dd510], 0x20
e7ef5: add      edi, dword ptr [0x18a28c]
e7efb: mov      esi, dword ptr [0x2dd510]
e7f01: cmp      esi, dword ptr [0x2dd514]
e7f07: jne      0xe7ca0
e7f0d: ret      
e7f0e: lea      eax, [esi + 0x100]
e7f14: mov      dword ptr [0x2dd518], eax
e7f19: mov      eax, dword ptr [esi]
e7f1b: mov      ebx, dword ptr [esi + 0x100]
e7f21: mov      ebp, dword ptr [esi + 0x200]
e7f27: add      eax, dword ptr [esi + 4]
e7f2a: add      ebx, dword ptr [esi + 0x104]
e7f30: add      ebp, dword ptr [esi + 0x204]
e7f36: add      eax, dword ptr [esi + 0x20]
e7f39: add      ebx, dword ptr [esi + 0x120]
e7f3f: add      ebp, dword ptr [esi + 0x220]
e7f45: add      eax, dword ptr [esi + 0x24]
e7f48: add      ebx, dword ptr [esi + 0x124]
e7f4e: add      ebp, dword ptr [esi + 0x224]
e7f54: sar      eax, 2
e7f57: sar      ebx, 2
e7f5a: sar      ebp, 2
e7f5d: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7f64: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7f6b: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7f72: add      ecx, dword ptr [ebx*4 + 0x2e071c]
e7f79: mov      ebx, dword ptr [ebx*4 + 0x2df71c]
e7f80: mov      ebp, dword ptr [eax + edx]
e7f83: or       ebp, dword ptr [eax + ecx]
e7f86: or       ebp, dword ptr [eax + ebx]
e7f89: mov      word ptr [edi], bp
e7f8c: mov      eax, dword ptr [esi + 8]
e7f8f: mov      ebx, dword ptr [esi + 0x108]
e7f95: mov      ebp, dword ptr [esi + 0x208]
e7f9b: add      eax, dword ptr [esi + 0xc]
e7f9e: add      ebx, dword ptr [esi + 0x10c]
e7fa4: add      ebp, dword ptr [esi + 0x20c]
e7faa: add      eax, dword ptr [esi + 0x28]
e7fad: add      ebx, dword ptr [esi + 0x128]
e7fb3: add      ebp, dword ptr [esi + 0x228]
e7fb9: add      eax, dword ptr [esi + 0x2c]
e7fbc: add      ebx, dword ptr [esi + 0x12c]
e7fc2: add      ebp, dword ptr [esi + 0x22c]
e7fc8: sar      eax, 2
e7fcb: sar      ebx, 2
e7fce: sar      ebp, 2
e7fd1: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e7fd8: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e7fdf: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e7fe6: add      ecx, dword ptr [ebx*4 + 0x2e071c]
e7fed: mov      ebx, dword ptr [ebx*4 + 0x2df71c]
e7ff4: mov      ebp, dword ptr [eax + edx]
e7ff7: or       ebp, dword ptr [eax + ecx]
e7ffa: or       ebp, dword ptr [eax + ebx]
e7ffd: mov      word ptr [edi + 2], bp
e8001: mov      eax, dword ptr [esi + 0x10]
e8004: mov      ebx, dword ptr [esi + 0x110]
e800a: mov      ebp, dword ptr [esi + 0x210]
e8010: add      eax, dword ptr [esi + 0x14]
e8013: add      ebx, dword ptr [esi + 0x114]
e8019: add      ebp, dword ptr [esi + 0x214]
e801f: add      eax, dword ptr [esi + 0x30]
e8022: add      ebx, dword ptr [esi + 0x130]
e8028: add      ebp, dword ptr [esi + 0x230]
e802e: add      eax, dword ptr [esi + 0x34]
e8031: add      ebx, dword ptr [esi + 0x134]
e8037: add      ebp, dword ptr [esi + 0x234]
e803d: sar      eax, 2
e8040: sar      ebx, 2
e8043: sar      ebp, 2
e8046: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e804d: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e8054: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e805b: add      ecx, dword ptr [ebx*4 + 0x2e071c]
e8062: mov      ebx, dword ptr [ebx*4 + 0x2df71c]
e8069: mov      ebp, dword ptr [eax + edx]
e806c: or       ebp, dword ptr [eax + ecx]
e806f: or       ebp, dword ptr [eax + ebx]
e8072: mov      word ptr [edi + 4], bp
e8076: mov      eax, dword ptr [esi + 0x18]
e8079: mov      ebx, dword ptr [esi + 0x118]
e807f: mov      ebp, dword ptr [esi + 0x218]
e8085: add      eax, dword ptr [esi + 0x1c]
e8088: add      ebx, dword ptr [esi + 0x11c]
e808e: add      ebp, dword ptr [esi + 0x21c]
e8094: add      eax, dword ptr [esi + 0x38]
e8097: add      ebx, dword ptr [esi + 0x138]
e809d: add      ebp, dword ptr [esi + 0x238]
e80a3: add      eax, dword ptr [esi + 0x3c]
e80a6: add      ebx, dword ptr [esi + 0x13c]
e80ac: add      ebp, dword ptr [esi + 0x23c]
e80b2: sar      eax, 2
e80b5: sar      ebx, 2
e80b8: sar      ebp, 2
e80bb: mov      ecx, dword ptr [eax*4 + 0x2dff1c]
e80c2: mov      edx, dword ptr [eax*4 + 0x2e0f1c]
e80c9: mov      eax, dword ptr [ebp*4 + 0x2def1c]
e80d0: add      ecx, dword ptr [ebx*4 + 0x2e071c]
e80d7: mov      ebx, dword ptr [ebx*4 + 0x2df71c]
e80de: mov      ebp, dword ptr [eax + edx]
e80e1: or       ebp, dword ptr [eax + ecx]
e80e4: or       ebp, dword ptr [eax + ebx]
e80e7: mov      word ptr [edi + 6], bp
e80eb: add      esi, 0x40
e80ee: add      edi, dword ptr [0x18a28c]
e80f4: cmp      esi, dword ptr [0x2dd518]
e80fa: jne      0xe7f19
e8100: ret      
e8101: pushal   
e8102: mov      esi, 0x18a2ec
e8107: mov      ecx, 0x40
e810c: sub      eax, eax
e810e: sub      edx, edx
e8110: mov      dl, byte ptr [esi]
e8112: inc      esi
e8113: shl      edx, 2
e8116: sub      edx, eax
e8118: mov      dword ptr [edi + 4], edx
e811b: add      edx, eax
e811d: mov      eax, edx
e811f: add      edi, 8
e8122: dec      ecx
e8123: jne      0xe810e
e8125: popal    
e8126: ret      
e8127: pushal   
e8128: mov      ebx, eax
e812a: mov      ecx, eax
e812c: and      eax, 7
e812f: and      ebx, 0x70
e8132: and      ecx, 0x700
e8138: sar      ebx, 4
e813b: sar      ecx, 8
e813e: pushal   
e813f: sub      ebx, ebx
e8141: mov      eax, ecx
e8143: mov      edi, 0x2de71c
e8148: call     0xe816e
e814d: popal    
e814e: pushal   
e814f: mov      eax, ebx
e8151: mov      ebx, ecx
e8153: mov      edi, 0x2ddf1c
e8158: call     0xe816e
e815d: popal    
e815e: pushal   
e815f: add      ebx, ecx
e8161: mov      edi, 0x2dd71c
e8166: call     0xe816e
e816b: popal    
e816c: popal    
e816d: ret      
e816e: mov      esi, 1
e8173: mov      cl, al
e8175: shl      esi, cl
e8177: dec      esi
e8178: sub      edi, 0x200
e817e: mov      ecx, 0x80
e8183: sub      eax, eax
e8185: rep stosd dword ptr es:[edi], eax
e8187: sub      ebp, ebp
e8189: mov      cl, bl
e818b: sub      eax, eax
e818d: mov      al, byte ptr [ebp + 0x18a4b0]
e8193: imul     esi
e8195: mov      ebx, 0xff
e819a: idiv     ebx
e819c: shl      eax, cl
e819e: stosd    dword ptr es:[edi], eax
e819f: inc      ebp
e81a0: cmp      ebp, 0x100
e81a6: jne      0xe818b
e81a8: mov      ecx, 0x80
e81ad: rep stosd dword ptr es:[edi], eax
e81af: ret      
e81b0: pushal   
e81b1: mov      dword ptr [0x2e152c], 0x100
e81bb: fild     dword ptr [0x2e152c]
e81c1: fstp     qword ptr [0x2e151c]
e81c7: mov      dword ptr [0x2e152c], 0x100
e81d1: fild     dword ptr [0x2e152c]
e81d7: fstp     qword ptr [0x2e1524]
e81dd: fld1     
e81df: mov      edi, 0x2def1c
e81e4: sub      eax, eax
e81e6: sub      esi, esi
e81e8: call     0xe8254
e81ed: fld      qword ptr [0x18a5b0]
e81f3: mov      edi, 0x2df71c
e81f8: mov      eax, 0xffffff80
e81fd: mov      esi, 0x2dd71c
e8202: call     0xe8254
e8207: fld      qword ptr [0x18a5b8]
e820d: mov      edi, 0x2dff1c
e8212: mov      eax, 0xffffff80
e8217: mov      esi, 0x2ddf1c
e821c: call     0xe8254
e8221: fld      qword ptr [0x18a5c0]
e8227: mov      edi, 0x2e071c
e822c: mov      eax, 0xffffff80
e8231: sub      esi, esi
e8233: call     0xe8254
e8238: fld      qword ptr [0x18a5c8]
e823e: mov      edi, 0x2e0f1c
e8243: mov      eax, 0xffffff80
e8248: mov      esi, 0x2de71c
e824d: call     0xe8254
e8252: popal    
e8253: ret      
e8254: fmul     qword ptr [0x2e151c]
e825a: fdiv     qword ptr [0x2e1524]
e8260: fld      st(0)
e8262: mov      dword ptr [0x2e152c], eax
e8267: fild     dword ptr [0x2e152c]
e826d: fmulp    st(1)
e826f: mov      eax, 0x80
e8274: mov      ebx, edi
e8276: sub      ebx, 4
e8279: fist     dword ptr [ebx]
e827b: shl      dword ptr [ebx], 2
e827e: add      dword ptr [ebx], esi
e8280: dec      eax
e8281: jne      0xe8276
e8283: mov      ecx, 0x100
e8288: fist     dword ptr [edi]
e828a: shl      dword ptr [edi], 2
e828d: add      dword ptr [edi], esi
e828f: fadd     st(1)
e8291: add      edi, 4
e8294: dec      ecx
e8295: jne      0xe8288
e8297: mov      eax, 0x80
e829c: mov      ebx, edi
e829e: fist     dword ptr [ebx]
e82a0: shl      dword ptr [ebx], 2
e82a3: add      dword ptr [ebx], esi
e82a5: add      ebx, 4
e82a8: dec      eax
e82a9: jne      0xe829e
e82ab: fstp     st(0)
e82ad: fstp     st(0)
e82af: ret      
e82b0: pushal   
e82b1: call     0xe8127
e82b6: call     0xe81b0
e82bb: mov      edi, 0x2dd0f0
e82c0: call     0xe8101
e82c5: mov      edi, 0x2dd2f0
e82ca: call     0xe8101
e82cf: mov      esi, 0x2dd2f0
e82d4: mov      dword ptr [0x2dbc4c], esi
e82da: mov      dword ptr [0x2dbc50], esi
e82e0: mov      esi, 0x2dd0f0
e82e5: mov      dword ptr [0x2dbc54], esi
e82eb: mov      dword ptr [0x2dbc58], esi
e82f1: mov      dword ptr [0x2dbc5c], esi
e82f7: mov      dword ptr [0x2dbc60], esi
e82fd: call     0xe767a
e8302: sub      eax, eax
e8304: mov      edi, 0x2dbc64
e8309: mov      ecx, 0x40
e830e: rep stosd dword ptr es:[edi], eax
e8310: mov      edi, 0x2dbd64
e8315: mov      ecx, 0x40
e831a: rep stosd dword ptr es:[edi], eax
e831c: mov      edi, 0x2dbe64
e8321: mov      ecx, 0x40
e8326: rep stosd dword ptr es:[edi], eax
e8328: mov      edi, 0x2dbf64
e832d: mov      ecx, 0x40
e8332: rep stosd dword ptr es:[edi], eax
e8334: mov      edi, 0x2dc064
e8339: mov      ecx, 0x40
e833e: rep stosd dword ptr es:[edi], eax
e8340: mov      edi, 0x2dc164
e8345: mov      ecx, 0x40
e834a: rep stosd dword ptr es:[edi], eax
e834c: popal    
e834d: ret      
e834e: ret      
e834f: ret      
e8350: mov      dword ptr [0x184584], 0
e835a: ret      
e835b: ret      
e835c: mov      dword ptr [0x184584], 0x1844c8
e8366: ret      
e8367: mov      dword ptr [0x184584], 0x184480
e8371: ret      
e8372: mov      dword ptr [0x184584], 0x1844a4
e837c: ret      
e837d: mov      ebx, dword ptr [0x1845a8]
e8383: mov      esi, dword ptr [ebx + 0x1c]
e8386: test     esi, esi
e8388: jne      0xe838d
e838a: lea      esi, [ebx + 0x20]
e838d: add      esi, eax
e838f: sub      ebx, ebx
e8391: sub      ecx, ecx
e8393: mov      dx, word ptr [esi]
e8396: mov      edi, 0x18445c
e839b: call     0xe2b16
e83a0: mov      dword ptr [0x184584], 0x18445c
e83aa: ret      
e83ab: mov      ebx, dword ptr [0x1845a8]
e83b1: mov      esi, dword ptr [ebx + 0x1c]
e83b4: test     esi, esi
e83b6: jne      0xe83bb
e83b8: lea      esi, [ebx + 0x20]
e83bb: add      esi, eax
e83bd: mov      bx, word ptr [esi]
e83c0: mov      cx, word ptr [esi + 2]
e83c4: mov      dx, word ptr [esi + 4]
e83c8: mov      edi, 0x18445c
e83cd: call     0xe2b16
e83d2: mov      dword ptr [0x184584], 0x18445c
e83dc: ret      
e83dd: mov      ebx, dword ptr [0x1845a8]
e83e3: mov      esi, dword ptr [ebx + 0x1c]
e83e6: test     esi, esi
e83e8: jne      0xe83ed
e83ea: lea      esi, [ebx + 0x20]
e83ed: add      esi, eax
e83ef: mov      bx, word ptr [esi]
e83f2: mov      cx, word ptr [esi + 2]
e83f6: mov      dx, word ptr [esi + 4]
e83fa: mov      edi, 0x18445c
e83ff: call     0xe29b3
e8404: mov      dword ptr [0x184584], 0x18445c
e840e: ret      
e840f: mov      dword ptr [0x184584], 0x1843cc
e8419: ret      
e841a: ret      
e841b: mov      dword ptr [0x184584], 0x1844c8
e8425: ret      
e8426: mov      dword ptr [0x184584], 0x184480
e8430: ret      
e8431: mov      dword ptr [0x184584], 0x1844a4
e843b: ret      
e843c: mov      ebx, dword ptr [0x1845a8]
e8442: mov      esi, dword ptr [ebx + 0x1c]
e8445: test     esi, esi
e8447: jne      0xe844c
e8449: lea      esi, [ebx + 0x20]
e844c: add      esi, eax
e844e: mov      ax, word ptr [esi]
e8451: mov      ebx, 0x1843cc
e8456: mov      edi, 0x18445c
e845b: call     0xe2f6f
e8460: mov      dword ptr [0x184584], 0x18445c
e846a: ret      
e846b: mov      ebx, dword ptr [0x1845a8]
e8471: mov      esi, dword ptr [ebx + 0x1c]
e8474: test     esi, esi
e8476: jne      0xe847b
e8478: lea      esi, [ebx + 0x20]
e847b: add      esi, eax
e847d: mov      bx, word ptr [esi]
e8480: mov      cx, word ptr [esi + 2]
e8484: mov      dx, word ptr [esi + 4]
e8488: mov      eax, ebx
e848a: or       ax, cx
e848d: je       0xe84b8
e848f: mov      edi, 0x184438
e8494: call     0xe2b16
e8499: mov      esi, 0x184438
e849e: mov      ebx, 0x1843cc
e84a3: mov      edi, 0x18445c
e84a8: call     0xe2c7f
e84ad: mov      dword ptr [0x184584], 0x18445c
e84b7: ret      
e84b8: mov      eax, edx
e84ba: push     eax
e84bb: mov      edi, 0x184438
e84c0: call     0xe2979
e84c5: pop      eax
e84c6: mov      ebx, 0x1843cc
e84cb: mov      edi, 0x18445c
e84d0: call     0xe2f6f
e84d5: mov      dword ptr [0x184584], 0x18445c
e84df: ret      
e84e0: mov      ebx, dword ptr [0x1845a8]
e84e6: mov      esi, dword ptr [ebx + 0x1c]
e84e9: test     esi, esi
e84eb: jne      0xe84f0
e84ed: lea      esi, [ebx + 0x20]
e84f0: add      esi, eax
e84f2: mov      bx, word ptr [esi]
e84f5: mov      cx, word ptr [esi + 2]
e84f9: mov      dx, word ptr [esi + 4]
e84fd: mov      eax, ebx
e84ff: or       ax, cx
e8502: je       0xe852d
e8504: mov      edi, 0x184438
e8509: call     0xe29b3
e850e: mov      esi, 0x184438
e8513: mov      ebx, 0x1843cc
e8518: mov      edi, 0x18445c
e851d: call     0xe2c7f
e8522: mov      dword ptr [0x184584], 0x18445c
e852c: ret      
e852d: mov      eax, edx
e852f: push     eax
e8530: mov      edi, 0x184438
e8535: call     0xe2979
e853a: pop      eax
e853b: mov      ebx, 0x1843cc
e8540: mov      edi, 0x18445c
e8545: call     0xe2f6f
e854a: mov      dword ptr [0x184584], 0x18445c
e8554: ret      
e8555: jmp      0xe2713
e855a: jmp      0xe261f
e855f: mov      ebx, dword ptr [0x1845a8]
e8565: mov      esi, dword ptr [ebx + 0x1c]
e8568: test     esi, esi
e856a: jne      0xe856f
e856c: lea      esi, [ebx + 0x20]
e856f: add      esi, eax
e8571: push     esi
e8572: mov      ebx, dword ptr [0x184584]
e8578: mov      esi, 0x18a648
e857d: call     0xe208a
e8582: mov      edx, ecx
e8584: add      dword ptr [0x184588], eax
e858a: add      dword ptr [0x18458c], ebx
e8590: add      dword ptr [0x184590], edx
e8596: pop      esi
e8597: mov      bx, word ptr [esi]
e859a: mov      cx, word ptr [esi + 2]
e859e: mov      dx, word ptr [esi + 4]
e85a2: mov      edi, 0x184438
e85a7: call     0xe2b16
e85ac: mov      esi, dword ptr [0x184584]
e85b2: mov      edi, 0x2e1548
e85b7: mov      ecx, 9
e85bc: rep movsd dword ptr es:[edi], dword ptr [esi]
e85be: mov      esi, 0x184438
e85c3: mov      ebx, 0x2e1548
e85c8: mov      edi, 0x18445c
e85cd: call     0xe2c7f
e85d2: mov      dword ptr [0x184584], 0x18445c
e85dc: ret      
e85dd: jmp      0xe3b86
e85e2: mov      eax, dword ptr [eax*4 + 0x187b6c]
e85e9: test     eax, eax
e85eb: je       0xe85f9
e85ed: mov      dword ptr [0x1845a4], eax
e85f2: add      eax, 0x2e
e85f5: mov      dword ptr [esp + 4], eax
e85f9: ret      
e85fa: mov      eax, dword ptr [0x1845a4]
e85ff: mov      ecx, dword ptr [0x18458c]
e8605: sub      ecx, dword ptr [eax]
e8607: mov      dword ptr [0x1845a0], ecx
e860d: ret      
e860e: mov      eax, dword ptr [0x1845a4]
e8613: mov      ebx, dword ptr [eax]
e8615: mov      edx, dword ptr [0x18458c]
e861b: mov      ecx, ebx
e861d: lea      ecx, [ecx*4]
e8624: cmp      edx, ecx
e8626: jl       0xe863b
e8628: lea      ecx, [ebx + ebx*4]
e862b: cmp      edx, ecx
e862d: jl       0xe8635
e862f: jmp      0xe48d0
e8634: ret      
e8635: jmp      0xe48d0
e863a: ret      
e863b: jmp      0xe48d0
e8640: ret      
e8641: jmp      0xe48db
e8646: jmp      0xe48e6
e864b: mov      eax, dword ptr [0x18458c]
e8650: mov      ebx, dword ptr [0x1845a4]
e8656: sub      eax, dword ptr [ebx]
e8658: sub      ecx, ecx
e865a: mov      cx, word ptr [esi]
e865d: add      esi, 2
e8660: cmp      eax, dword ptr [edi]
e8662: jl       0xe8670
e8664: add      esi, 4
e8667: add      edi, 4
e866a: dec      ecx
e866b: jne      0xe8660
e866d: sub      esi, 4
e8670: mov      eax, dword ptr [esi]
e8672: mov      eax, dword ptr [eax*4 + 0x187b6c]
e8679: test     eax, eax
e867b: je       0xe8689
e867d: mov      dword ptr [0x1845a4], eax
e8682: add      eax, 0x2e
e8685: mov      dword ptr [esp + 4], eax
e8689: ret      
e868a: mov      edi, 0x18a608
e868f: jmp      0xe864b
e8691: mov      edi, 0x18a618
e8696: jmp      0xe864b
e8698: mov      edi, 0x18a628
e869d: jmp      0xe864b
e869f: mov      edi, 0x18a638
e86a4: jmp      0xe864b
e86a6: mov      eax, dword ptr [0x18458c]
e86ab: mov      ebx, dword ptr [0x1845a4]
e86b1: sub      eax, dword ptr [ebx]
e86b3: cmp      eax, dword ptr [edi]
e86b5: jl       0xe86bc
e86b7: jmp      0xe3b86
e86bc: ret      
e86bd: mov      edi, 0x18a608
e86c2: jmp      0xe86a6
e86c4: mov      edi, 0x18a618
e86c9: jmp      0xe86a6
e86cb: mov      edi, 0x18a628
e86d0: jmp      0xe86a6
e86d2: mov      edi, 0x18a638
e86d7: jmp      0xe86a6
e86d9: cmp      eax, 4
e86dc: jae      0xe86f0
e86de: cmp      ebx, 4
e86e1: jae      0xe86f0
e86e3: mov      eax, dword ptr [eax*4 + 0x18a5f8]
e86ea: mov      dword ptr [eax + ebx*4], ecx
e86ed: sub      eax, eax
e86ef: ret      
e86f0: mov      eax, 0xffffffff
e86f5: ret      
e86f6: mov      ecx, 0x30
e86fb: imul     ecx
e86fd: add      edi, eax
e86ff: mov      esi, 0x184588
e8704: movsd    dword ptr es:[edi], dword ptr [esi]
e8705: movsd    dword ptr es:[edi], dword ptr [esi]
e8706: movsd    dword ptr es:[edi], dword ptr [esi]
e8707: mov      esi, dword ptr [0x184584]
e870d: mov      ecx, 0x24
e8712: sar      ecx, 2
e8715: rep movsd dword ptr es:[edi], dword ptr [esi]
e8717: jae      0xe871b
e8719: movsw    word ptr es:[edi], word ptr [esi]
e871b: ret      
e871c: mov      eax, dword ptr [esi]
e871e: mov      ebx, dword ptr [esi + 4]
e8721: mov      ecx, dword ptr [esi + 8]
e8724: mov      dword ptr [0x18a648], eax
e8729: mov      dword ptr [0x18a64c], ebx
e872f: mov      dword ptr [0x18a650], ecx
e8735: mov      eax, dword ptr [esi + 0xc]
e8738: mov      ebx, dword ptr [esi + 0x10]
e873b: mov      ecx, dword ptr [esi + 0x14]
e873e: mov      dword ptr [0x184564], eax
e8743: mov      dword ptr [0x184568], ebx
e8749: mov      dword ptr [0x18456c], ecx
e874f: mov      edi, dword ptr [0x18a654]
e8755: mov      eax, dword ptr [0x184584]
e875a: stosd    dword ptr es:[edi], eax
e875b: mov      esi, dword ptr [0x184584]
e8761: mov      ecx, 0x24
e8766: sar      ecx, 2
e8769: rep movsd dword ptr es:[edi], dword ptr [esi]
e876b: jae      0xe876f
e876d: movsw    word ptr es:[edi], word ptr [esi]
e876f: mov      esi, 0x184588
e8774: mov      ecx, 3
e8779: rep movsd dword ptr es:[edi], dword ptr [esi]
e877b: mov      dword ptr [0x18a654], edi
e8781: ret      
e8782: mov      eax, dword ptr [esi + 0xc]
e8785: mov      ebx, dword ptr [esi + 0x10]
e8788: mov      ecx, dword ptr [esi + 0x14]
e878b: sub      eax, eax
e878d: sub      ebx, ebx
e878f: sub      ecx, ecx
e8791: mov      dword ptr [0x184564], eax
e8796: mov      dword ptr [0x184568], ebx
e879c: mov      dword ptr [0x18456c], ecx
e87a2: mov      esi, dword ptr [0x18a654]
e87a8: sub      esi, 0x34
e87ab: lodsd    eax, dword ptr [esi]
e87ac: mov      dword ptr [0x184584], eax
e87b1: mov      edi, dword ptr [0x184584]
e87b7: mov      ecx, 0x24
e87bc: sar      ecx, 2
e87bf: rep movsd dword ptr es:[edi], dword ptr [esi]
e87c1: jae      0xe87c5
e87c3: movsw    word ptr es:[edi], word ptr [esi]
e87c5: mov      edi, 0x184588
e87ca: mov      ecx, 3
e87cf: rep movsd dword ptr es:[edi], dword ptr [esi]
e87d1: sub      dword ptr [0x18a654], 0x34
e87d8: ret      
e87d9: add      byte ptr [eax], al
e87db: add      byte ptr [eax], al
e87dd: add      byte ptr [eax], al
e87df: add      byte ptr [ebx - 0x77fa3818], cl
e87e5: sbb      byte ptr [esi], ch
e87e7: add      byte ptr [eax + ebx + 0x168b002e], cl
e87ee: mov      dword ptr [esi + ebp*4], edx
e87f1: mov      edi, 0x2e1a3c
e87f6: push     edi
e87f7: mov      ecx, dword ptr [esi]
e87f9: mov      eax, dword ptr [ecx + 0xc]
e87fc: mov      edx, dword ptr [esi + 4]
e87ff: mov      ebx, dword ptr [edx + 0xc]
e8802: cmp      eax, dword ptr [0x185588]
e8808: jg       0xe883f
e880a: cmp      eax, dword ptr [0x185578]
e8810: jl       0xe8865
e8812: mov      dword ptr [edi], ecx
e8814: add      edi, 4
e8817: cmp      ebx, dword ptr [0x185588]
e881d: jg       0xe8833
e881f: cmp      ebx, dword ptr [0x185578]
e8825: jge      0xe8889
e8827: mov      eax, 0x185578
e882c: call     0xe88a0
e8831: jmp      0xe8889
e8833: mov      eax, 0x185588
e8838: call     0xe88a0
e883d: jmp      0xe8889
e883f: cmp      ebx, dword ptr [0x185588]
e8845: jg       0xe8889
e8847: mov      eax, 0x185588
e884c: call     0xe88a0
e8851: cmp      ebx, dword ptr [0x185578]
e8857: jge      0xe8889
e8859: mov      eax, 0x185578
e885e: call     0xe88a0
e8863: jmp      0xe8889
e8865: cmp      ebx, dword ptr [0x185578]
e886b: jl       0xe8889
e886d: mov      eax, 0x185578
e8872: call     0xe88a0
e8877: cmp      ebx, dword ptr [0x185588]
e887d: jle      0xe8889
e887f: mov      eax, 0x185588
e8884: call     0xe88a0
e8889: mov      eax, ebx
e888b: mov      ecx, edx
e888d: add      esi, 4
e8890: dec      ebp
e8891: jne      0xe87fc
e8897: pop      esi
e8898: mov      eax, edi
e889a: sub      eax, esi
e889c: sar      eax, 2
e889f: ret      
e88a0: fld      dword ptr [eax]
e88a2: fsub     dword ptr [ecx + 0xc]
e88a5: fld      dword ptr [edx + 0xc]
e88a8: fsub     dword ptr [ecx + 0xc]
e88ab: fdivp    st(1)
e88ad: push     esi
e88ae: mov      esi, dword ptr [0x2e1888]
e88b4: add      dword ptr [0x2e1888], 0x24
e88bb: mov      dword ptr [edi], esi
e88bd: add      edi, 4
e88c0: mov      eax, dword ptr [eax]
e88c2: mov      dword ptr [esi + 0xc], eax
e88c5: cmp      eax, dword ptr [0x185588]
e88cb: je       0xe88fe
e88cd: mov      eax, dword ptr [0x18557c]
e88d2: mov      dword ptr [esi + 0x14], eax
e88d5: fld      dword ptr [edx + 8]
e88d8: fsub     dword ptr [ecx + 8]
e88db: fmul     st(1)
e88dd: fadd     dword ptr [ecx + 8]
e88e0: fadd     dword ptr [0x18555c]
e88e6: fstp     dword ptr [esi]
e88e8: fld      dword ptr [ecx + 0x10]
e88eb: fsub     dword ptr [edx + 0x10]
e88ee: fmul     st(1)
e88f0: fsub     dword ptr [ecx + 0x10]
e88f3: fadd     dword ptr [0x185560]
e88f9: fstp     dword ptr [esi + 4]
e88fc: jmp      0xe8939
e88fe: mov      eax, dword ptr [0x18558c]
e8903: mov      dword ptr [esi + 0x14], eax
e8906: fld      dword ptr [edx + 8]
e8909: fsub     dword ptr [ecx + 8]
e890c: fmul     st(1)
e890e: fadd     dword ptr [ecx + 8]
e8911: fmul     dword ptr [0x185580]
e8917: fadd     dword ptr [0x18555c]
e891d: fstp     dword ptr [esi]
e891f: fld      dword ptr [ecx + 0x10]
e8922: fsub     dword ptr [edx + 0x10]
e8925: fmul     st(1)
e8927: fsub     dword ptr [ecx + 0x10]
e892a: fmul     dword ptr [0x185580]
e8930: fadd     dword ptr [0x185560]
e8936: fstp     dword ptr [esi + 4]
e8939: fstp     st(0)
e893b: pop      esi
e893c: ret      
e893d: mov      ebp, eax
e893f: mov      dword ptr [0x2e1888], 0x2e188c
e8949: mov      edx, dword ptr [esi]
e894b: mov      dword ptr [esi + ebp*4], edx
e894e: mov      edi, 0x2e1a3c
e8953: push     edi
e8954: mov      ecx, dword ptr [esi]
e8956: mov      eax, dword ptr [ecx + 0xc]
e8959: mov      edx, dword ptr [esi + 4]
e895c: mov      ebx, dword ptr [edx + 0xc]
e895f: cmp      eax, dword ptr [0x185588]
e8965: jg       0xe899c
e8967: cmp      eax, dword ptr [0x185578]
e896d: jl       0xe89c2
e896f: mov      dword ptr [edi], ecx
e8971: add      edi, 4
e8974: cmp      ebx, dword ptr [0x185588]
e897a: jg       0xe8990
e897c: cmp      ebx, dword ptr [0x185578]
e8982: jge      0xe89e6
e8984: mov      eax, 0x185578
e8989: call     0xe89fd
e898e: jmp      0xe89e6
e8990: mov      eax, 0x185588
e8995: call     0xe89fd
e899a: jmp      0xe89e6
e899c: cmp      ebx, dword ptr [0x185588]
e89a2: jg       0xe89e6
e89a4: mov      eax, 0x185588
e89a9: call     0xe89fd
e89ae: cmp      ebx, dword ptr [0x185578]
e89b4: jge      0xe89e6
e89b6: mov      eax, 0x185578
e89bb: call     0xe89fd
e89c0: jmp      0xe89e6
e89c2: cmp      ebx, dword ptr [0x185578]
e89c8: jl       0xe89e6
e89ca: mov      eax, 0x185578
e89cf: call     0xe89fd
e89d4: cmp      ebx, dword ptr [0x185588]
e89da: jle      0xe89e6
e89dc: mov      eax, 0x185588
e89e1: call     0xe89fd
e89e6: mov      eax, ebx
e89e8: mov      ecx, edx
e89ea: add      esi, 4
e89ed: dec      ebp
e89ee: jne      0xe8959
e89f4: pop      esi
e89f5: mov      eax, edi
e89f7: sub      eax, esi
e89f9: sar      eax, 2
e89fc: ret      
e89fd: fld      dword ptr [eax]
e89ff: fsub     dword ptr [ecx + 0xc]
e8a02: fld      dword ptr [edx + 0xc]
e8a05: fsub     dword ptr [ecx + 0xc]
e8a08: fdivp    st(1)
e8a0a: push     esi
e8a0b: mov      esi, dword ptr [0x2e1888]
e8a11: add      dword ptr [0x2e1888], 0x24
e8a18: mov      dword ptr [edi], esi
e8a1a: add      edi, 4
e8a1d: mov      eax, dword ptr [eax]
e8a1f: mov      dword ptr [esi + 0xc], eax
e8a22: cmp      eax, dword ptr [0x185588]
e8a28: je       0xe8a5b
e8a2a: mov      eax, dword ptr [0x18557c]
e8a2f: mov      dword ptr [esi + 0x14], eax
e8a32: fld      dword ptr [edx + 8]
e8a35: fsub     dword ptr [ecx + 8]
e8a38: fmul     st(1)
e8a3a: fadd     dword ptr [ecx + 8]
e8a3d: fadd     dword ptr [0x18555c]
e8a43: fstp     dword ptr [esi]
e8a45: fld      dword ptr [ecx + 0x10]
e8a48: fsub     dword ptr [edx + 0x10]
e8a4b: fmul     st(1)
e8a4d: fsub     dword ptr [ecx + 0x10]
e8a50: fadd     dword ptr [0x185560]
e8a56: fstp     dword ptr [esi + 4]
e8a59: jmp      0xe8a96
e8a5b: mov      eax, dword ptr [0x18558c]
e8a60: mov      dword ptr [esi + 0x14], eax
e8a63: fld      dword ptr [edx + 8]
e8a66: fsub     dword ptr [ecx + 8]
e8a69: fmul     st(1)
e8a6b: fadd     dword ptr [ecx + 8]
e8a6e: fmul     dword ptr [0x185580]
e8a74: fadd     dword ptr [0x18555c]
e8a7a: fstp     dword ptr [esi]
e8a7c: fld      dword ptr [ecx + 0x10]
e8a7f: fsub     dword ptr [edx + 0x10]
e8a82: fmul     st(1)
e8a84: fsub     dword ptr [ecx + 0x10]
e8a87: fmul     dword ptr [0x185580]
e8a8d: fadd     dword ptr [0x185560]
e8a93: fstp     dword ptr [esi + 4]
e8a96: fld      dword ptr [edx + 0x18]
e8a99: fsub     dword ptr [ecx + 0x18]
e8a9c: fmul     st(1)
e8a9e: fadd     dword ptr [ecx + 0x18]
e8aa1: fstp     dword ptr [esi + 0x18]
e8aa4: fstp     st(0)
e8aa6: pop      esi
e8aa7: ret      
e8aa8: mov      ebp, eax
e8aaa: mov      dword ptr [0x2e1888], 0x2e188c
e8ab4: mov      edx, dword ptr [esi]
e8ab6: mov      dword ptr [esi + ebp*4], edx
e8ab9: mov      edi, 0x2e1a3c
e8abe: push     edi
e8abf: mov      ecx, dword ptr [esi]
e8ac1: mov      eax, dword ptr [ecx + 0xc]
e8ac4: mov      edx, dword ptr [esi + 4]
e8ac7: mov      ebx, dword ptr [edx + 0xc]
e8aca: cmp      eax, dword ptr [0x185588]
e8ad0: jg       0xe8b07
e8ad2: cmp      eax, dword ptr [0x185578]
e8ad8: jl       0xe8b2d
e8ada: mov      dword ptr [edi], ecx
e8adc: add      edi, 4
e8adf: cmp      ebx, dword ptr [0x185588]
e8ae5: jg       0xe8afb
e8ae7: cmp      ebx, dword ptr [0x185578]
e8aed: jge      0xe8b51
e8aef: mov      eax, 0x185578
e8af4: call     0xe8b68
e8af9: jmp      0xe8b51
e8afb: mov      eax, 0x185588
e8b00: call     0xe8b68
e8b05: jmp      0xe8b51
e8b07: cmp      ebx, dword ptr [0x185588]
e8b0d: jg       0xe8b51
e8b0f: mov      eax, 0x185588
e8b14: call     0xe8b68
e8b19: cmp      ebx, dword ptr [0x185578]
e8b1f: jge      0xe8b51
e8b21: mov      eax, 0x185578
e8b26: call     0xe8b68
e8b2b: jmp      0xe8b51
e8b2d: cmp      ebx, dword ptr [0x185578]
e8b33: jl       0xe8b51
e8b35: mov      eax, 0x185578
e8b3a: call     0xe8b68
e8b3f: cmp      ebx, dword ptr [0x185588]
e8b45: jle      0xe8b51
e8b47: mov      eax, 0x185588
e8b4c: call     0xe8b68
e8b51: mov      eax, ebx
e8b53: mov      ecx, edx
e8b55: add      esi, 4
e8b58: dec      ebp
e8b59: jne      0xe8ac4
e8b5f: pop      esi
e8b60: mov      eax, edi
e8b62: sub      eax, esi
e8b64: sar      eax, 2
e8b67: ret      
e8b68: fld      dword ptr [eax]
e8b6a: fsub     dword ptr [ecx + 0xc]
e8b6d: fld      dword ptr [edx + 0xc]
e8b70: fsub     dword ptr [ecx + 0xc]
e8b73: fdivp    st(1)
e8b75: push     esi
e8b76: mov      esi, dword ptr [0x2e1888]
e8b7c: add      dword ptr [0x2e1888], 0x24
e8b83: mov      dword ptr [edi], esi
e8b85: add      edi, 4
e8b88: mov      eax, dword ptr [eax]
e8b8a: mov      dword ptr [esi + 0xc], eax
e8b8d: cmp      eax, dword ptr [0x185588]
e8b93: je       0xe8bc6
e8b95: mov      eax, dword ptr [0x18557c]
e8b9a: mov      dword ptr [esi + 0x14], eax
e8b9d: fld      dword ptr [edx + 8]
e8ba0: fsub     dword ptr [ecx + 8]
e8ba3: fmul     st(1)
e8ba5: fadd     dword ptr [ecx + 8]
e8ba8: fadd     dword ptr [0x18555c]
e8bae: fstp     dword ptr [esi]
e8bb0: fld      dword ptr [ecx + 0x10]
e8bb3: fsub     dword ptr [edx + 0x10]
e8bb6: fmul     st(1)
e8bb8: fsub     dword ptr [ecx + 0x10]
e8bbb: fadd     dword ptr [0x185560]
e8bc1: fstp     dword ptr [esi + 4]
e8bc4: jmp      0xe8c01
e8bc6: mov      eax, dword ptr [0x18558c]
e8bcb: mov      dword ptr [esi + 0x14], eax
e8bce: fld      dword ptr [edx + 8]
e8bd1: fsub     dword ptr [ecx + 8]
e8bd4: fmul     st(1)
e8bd6: fadd     dword ptr [ecx + 8]
e8bd9: fmul     dword ptr [0x185580]
e8bdf: fadd     dword ptr [0x18555c]
e8be5: fstp     dword ptr [esi]
e8be7: fld      dword ptr [ecx + 0x10]
e8bea: fsub     dword ptr [edx + 0x10]
e8bed: fmul     st(1)
e8bef: fsub     dword ptr [ecx + 0x10]
e8bf2: fmul     dword ptr [0x185580]
e8bf8: fadd     dword ptr [0x185560]
e8bfe: fstp     dword ptr [esi + 4]
e8c01: fld      dword ptr [edx + 0x18]
e8c04: fsub     dword ptr [ecx + 0x18]
e8c07: fmul     st(1)
e8c09: fadd     dword ptr [ecx + 0x18]
e8c0c: fstp     dword ptr [esi + 0x18]
e8c0f: fld      dword ptr [edx + 0x1c]
e8c12: fsub     dword ptr [ecx + 0x1c]
e8c15: fmul     st(1)
e8c17: fadd     dword ptr [ecx + 0x1c]
e8c1a: fstp     dword ptr [esi + 0x1c]
e8c1d: fstp     st(0)
e8c1f: pop      esi
e8c20: ret      
e8c21: mov      ebp, eax
e8c23: mov      dword ptr [0x2e1b5c], 0x2e1b60
e8c2d: mov      edx, dword ptr [esi]
e8c2f: mov      dword ptr [esi + ebp*4], edx
e8c32: mov      edi, 0x2e1d10
e8c37: push     edi
e8c38: mov      ecx, dword ptr [esi]
e8c3a: mov      eax, dword ptr [ecx]
e8c3c: mov      edx, dword ptr [esi + 4]
e8c3f: cmp      eax, dword ptr [0x18556c]
e8c45: mov      ebx, dword ptr [edx]
e8c47: ja       0xe8c7f
e8c49: mov      dword ptr [edi], ecx
e8c4b: add      edi, 4
e8c4e: cmp      ebx, dword ptr [0x18556c]
e8c54: ja       0xe8c65
e8c56: mov      eax, ebx
e8c58: mov      ecx, edx
e8c5a: add      esi, 4
e8c5d: dec      ebp
e8c5e: jne      0xe8c3c
e8c60: jmp      0xe8ce5
e8c65: jl       0xe8c73
e8c67: mov      eax, 0x18556c
e8c6c: call     0xe8db7
e8c71: jmp      0xe8cd7
e8c73: mov      eax, 0x18bafc
e8c78: call     0xe8db7
e8c7d: jmp      0xe8cd7
e8c7f: cmp      ebx, dword ptr [0x18556c]
e8c85: ja       0xe8ca3
e8c87: test     eax, eax
e8c89: jl       0xe8c97
e8c8b: mov      eax, 0x18556c
e8c90: call     0xe8db7
e8c95: jmp      0xe8cd7
e8c97: mov      eax, 0x18bafc
e8c9c: call     0xe8db7
e8ca1: jmp      0xe8cd7
e8ca3: jl       0xe8cbf
e8ca5: test     eax, eax
e8ca7: jge      0xe8cd7
e8ca9: mov      eax, 0x18bafc
e8cae: call     0xe8db7
e8cb3: mov      eax, 0x18556c
e8cb8: call     0xe8db7
e8cbd: jmp      0xe8cd7
e8cbf: test     eax, eax
e8cc1: jl       0xe8cd7
e8cc3: mov      eax, 0x18556c
e8cc8: call     0xe8db7
e8ccd: mov      eax, 0x18bafc
e8cd2: call     0xe8db7
e8cd7: mov      eax, ebx
e8cd9: mov      ecx, edx
e8cdb: add      esi, 4
e8cde: dec      ebp
e8cdf: jne      0xe8c3c
e8ce5: pop      esi
e8ce6: mov      ebp, edi
e8ce8: sub      ebp, esi
e8cea: jle      0xe8db4
e8cf0: sar      ebp, 2
e8cf3: mov      edx, dword ptr [esi]
e8cf5: mov      dword ptr [esi + ebp*4], edx
e8cf8: add      edi, 4
e8cfb: push     edi
e8cfc: mov      ecx, dword ptr [esi]
e8cfe: mov      eax, dword ptr [ecx + 4]
e8d01: mov      edx, dword ptr [esi + 4]
e8d04: cmp      eax, dword ptr [0x185570]
e8d0a: mov      ebx, dword ptr [edx + 4]
e8d0d: ja       0xe8d45
e8d0f: mov      dword ptr [edi], ecx
e8d11: add      edi, 4
e8d14: cmp      ebx, dword ptr [0x185570]
e8d1a: ja       0xe8d2b
e8d1c: mov      eax, ebx
e8d1e: mov      ecx, edx
e8d20: add      esi, 4
e8d23: dec      ebp
e8d24: jne      0xe8d01
e8d26: jmp      0xe8dab
e8d2b: jl       0xe8d39
e8d2d: mov      eax, 0x185570
e8d32: call     0xe8e1a
e8d37: jmp      0xe8d9d
e8d39: mov      eax, 0x18bafc
e8d3e: call     0xe8e1a
e8d43: jmp      0xe8d9d
e8d45: cmp      ebx, dword ptr [0x185570]
e8d4b: ja       0xe8d69
e8d4d: test     eax, eax
e8d4f: jl       0xe8d5d
e8d51: mov      eax, 0x185570
e8d56: call     0xe8e1a
e8d5b: jmp      0xe8d9d
e8d5d: mov      eax, 0x18bafc
e8d62: call     0xe8e1a
e8d67: jmp      0xe8d9d
e8d69: jl       0xe8d85
e8d6b: test     eax, eax
e8d6d: jge      0xe8d9d
e8d6f: mov      eax, 0x18bafc
e8d74: call     0xe8e1a
e8d79: mov      eax, 0x185570
e8d7e: call     0xe8e1a
e8d83: jmp      0xe8d9d
e8d85: test     eax, eax
e8d87: jl       0xe8d9d
e8d89: mov      eax, 0x185570
e8d8e: call     0xe8e1a
e8d93: mov      eax, 0x18bafc
e8d98: call     0xe8e1a
e8d9d: mov      eax, ebx
e8d9f: mov      ecx, edx
e8da1: add      esi, 4
e8da4: dec      ebp
e8da5: jne      0xe8d01
e8dab: pop      esi
e8dac: mov      eax, edi
e8dae: sub      eax, esi
e8db0: sar      eax, 2
e8db3: ret      
e8db4: sub      eax, eax
e8db6: ret      
e8db7: fld      dword ptr [eax]
e8db9: fsub     dword ptr [ecx]
e8dbb: fld      dword ptr [edx]
e8dbd: fsub     dword ptr [ecx]
e8dbf: fdivp    st(1)
e8dc1: push     ebx
e8dc2: push     esi
e8dc3: mov      esi, dword ptr [0x2e1b5c]
e8dc9: add      dword ptr [0x2e1b5c], 0x24
e8dd0: mov      dword ptr [edi], esi
e8dd2: add      edi, 4
e8dd5: mov      ebx, dword ptr [eax]
e8dd7: mov      dword ptr [esi], ebx
e8dd9: fld      dword ptr [edx + 4]
e8ddc: fsub     dword ptr [ecx + 4]
e8ddf: fmul     st(1)
e8de1: fadd     dword ptr [ecx + 4]
e8de4: fstp     dword ptr [esi + 4]
e8de7: fld      dword ptr [edx + 0x14]
e8dea: fsub     dword ptr [ecx + 0x14]
e8ded: fmulp    st(1)
e8def: fadd     dword ptr [ecx + 0x14]
e8df2: fstp     dword ptr [esi + 0x14]
e8df5: fld      dword ptr [eax]
e8df7: fsub     dword ptr [ecx]
e8df9: fmul     dword ptr [ecx + 0xc]
e8dfc: fld      dword ptr [edx]
e8dfe: fsub     dword ptr [eax]
e8e00: fmul     dword ptr [edx + 0xc]
e8e03: fadd     st(1)
e8e05: fdivp    st(1)
e8e07: fld      dword ptr [edx + 0xc]
e8e0a: fsub     dword ptr [ecx + 0xc]
e8e0d: fmul     st(1)
e8e0f: fadd     dword ptr [ecx + 0xc]
e8e12: fstp     dword ptr [esi + 0xc]
e8e15: fstp     st(0)
e8e17: pop      esi
e8e18: pop      ebx
e8e19: ret      
e8e1a: fld      dword ptr [eax]
e8e1c: fsub     dword ptr [ecx + 4]
e8e1f: fld      dword ptr [edx + 4]
e8e22: fsub     dword ptr [ecx + 4]
e8e25: fdivp    st(1)
e8e27: push     ebx
e8e28: push     esi
e8e29: mov      esi, dword ptr [0x2e1b5c]
e8e2f: add      dword ptr [0x2e1b5c], 0x24
e8e36: mov      dword ptr [edi], esi
e8e38: add      edi, 4
e8e3b: mov      ebx, dword ptr [eax]
e8e3d: mov      dword ptr [esi + 4], ebx
e8e40: fld      dword ptr [edx]
e8e42: fsub     dword ptr [ecx]
e8e44: fmul     st(1)
e8e46: fadd     dword ptr [ecx]
e8e48: fstp     dword ptr [esi]
e8e4a: fld      dword ptr [edx + 0x14]
e8e4d: fsub     dword ptr [ecx + 0x14]
e8e50: fmulp    st(1)
e8e52: fadd     dword ptr [ecx + 0x14]
e8e55: fstp     dword ptr [esi + 0x14]
e8e58: fld      dword ptr [eax]
e8e5a: fsub     dword ptr [ecx + 4]
e8e5d: fmul     dword ptr [ecx + 0xc]
e8e60: fld      dword ptr [edx + 4]
e8e63: fsub     dword ptr [eax]
e8e65: fmul     dword ptr [edx + 0xc]
e8e68: fadd     st(1)
e8e6a: fdivp    st(1)
e8e6c: fld      dword ptr [edx + 0xc]
e8e6f: fsub     dword ptr [ecx + 0xc]
e8e72: fmul     st(1)
e8e74: fadd     dword ptr [ecx + 0xc]
e8e77: fstp     dword ptr [esi + 0xc]
e8e7a: fstp     st(0)
e8e7c: pop      esi
e8e7d: pop      ebx
e8e7e: ret      
e8e7f: mov      ebp, eax
e8e81: mov      dword ptr [0x2e1b5c], 0x2e1b60
e8e8b: mov      edx, dword ptr [esi]
e8e8d: mov      dword ptr [esi + ebp*4], edx
e8e90: mov      edi, 0x2e1d10
e8e95: push     edi
e8e96: mov      ecx, dword ptr [esi]
e8e98: mov      eax, dword ptr [ecx]
e8e9a: mov      edx, dword ptr [esi + 4]
e8e9d: cmp      eax, dword ptr [0x18556c]
e8ea3: mov      ebx, dword ptr [edx]
e8ea5: ja       0xe8edd
e8ea7: mov      dword ptr [edi], ecx
e8ea9: add      edi, 4
e8eac: cmp      ebx, dword ptr [0x18556c]
e8eb2: ja       0xe8ec3
e8eb4: mov      eax, ebx
e8eb6: mov      ecx, edx
e8eb8: add      esi, 4
e8ebb: dec      ebp
e8ebc: jne      0xe8e9a
e8ebe: jmp      0xe8f43
e8ec3: jl       0xe8ed1
e8ec5: mov      eax, 0x18556c
e8eca: call     0xe9015
e8ecf: jmp      0xe8f35
e8ed1: mov      eax, 0x18bafc
e8ed6: call     0xe9015
e8edb: jmp      0xe8f35
e8edd: cmp      ebx, dword ptr [0x18556c]
e8ee3: ja       0xe8f01
e8ee5: test     eax, eax
e8ee7: jl       0xe8ef5
e8ee9: mov      eax, 0x18556c
e8eee: call     0xe9015
e8ef3: jmp      0xe8f35
e8ef5: mov      eax, 0x18bafc
e8efa: call     0xe9015
e8eff: jmp      0xe8f35
e8f01: jl       0xe8f1d
e8f03: test     eax, eax
e8f05: jge      0xe8f35
e8f07: mov      eax, 0x18bafc
e8f0c: call     0xe9015
e8f11: mov      eax, 0x18556c
e8f16: call     0xe9015
e8f1b: jmp      0xe8f35
e8f1d: test     eax, eax
e8f1f: jl       0xe8f35
e8f21: mov      eax, 0x18556c
e8f26: call     0xe9015
e8f2b: mov      eax, 0x18bafc
e8f30: call     0xe9015
e8f35: mov      eax, ebx
e8f37: mov      ecx, edx
e8f39: add      esi, 4
e8f3c: dec      ebp
e8f3d: jne      0xe8e9a
e8f43: pop      esi
e8f44: mov      ebp, edi
e8f46: sub      ebp, esi
e8f48: jle      0xe9012
e8f4e: sar      ebp, 2
e8f51: mov      edx, dword ptr [esi]
e8f53: mov      dword ptr [esi + ebp*4], edx
e8f56: add      edi, 4
e8f59: push     edi
e8f5a: mov      ecx, dword ptr [esi]
e8f5c: mov      eax, dword ptr [ecx + 4]
e8f5f: mov      edx, dword ptr [esi + 4]
e8f62: cmp      eax, dword ptr [0x185570]
e8f68: mov      ebx, dword ptr [edx + 4]
e8f6b: ja       0xe8fa3
e8f6d: mov      dword ptr [edi], ecx
e8f6f: add      edi, 4
e8f72: cmp      ebx, dword ptr [0x185570]
e8f78: ja       0xe8f89
e8f7a: mov      eax, ebx
e8f7c: mov      ecx, edx
e8f7e: add      esi, 4
e8f81: dec      ebp
e8f82: jne      0xe8f5f
e8f84: jmp      0xe9009
e8f89: jl       0xe8f97
e8f8b: mov      eax, 0x185570
e8f90: call     0xe9086
e8f95: jmp      0xe8ffb
e8f97: mov      eax, 0x18bafc
e8f9c: call     0xe9086
e8fa1: jmp      0xe8ffb
e8fa3: cmp      ebx, dword ptr [0x185570]
e8fa9: ja       0xe8fc7
e8fab: test     eax, eax
e8fad: jl       0xe8fbb
e8faf: mov      eax, 0x185570
e8fb4: call     0xe9086
e8fb9: jmp      0xe8ffb
e8fbb: mov      eax, 0x18bafc
e8fc0: call     0xe9086
e8fc5: jmp      0xe8ffb
e8fc7: jl       0xe8fe3
e8fc9: test     eax, eax
e8fcb: jge      0xe8ffb
e8fcd: mov      eax, 0x18bafc
e8fd2: call     0xe9086
e8fd7: mov      eax, 0x185570
e8fdc: call     0xe9086
e8fe1: jmp      0xe8ffb
e8fe3: test     eax, eax
e8fe5: jl       0xe8ffb
e8fe7: mov      eax, 0x185570
e8fec: call     0xe9086
e8ff1: mov      eax, 0x18bafc
e8ff6: call     0xe9086
e8ffb: mov      eax, ebx
e8ffd: mov      ecx, edx
e8fff: add      esi, 4
e9002: dec      ebp
e9003: jne      0xe8f5f
e9009: pop      esi
e900a: mov      eax, edi
e900c: sub      eax, esi
e900e: sar      eax, 2
e9011: ret      
e9012: sub      eax, eax
e9014: ret      
e9015: fld      dword ptr [eax]
e9017: fsub     dword ptr [ecx]
e9019: fld      dword ptr [edx]
e901b: fsub     dword ptr [ecx]
e901d: fdivp    st(1)
e901f: push     ebx
e9020: push     esi
e9021: mov      esi, dword ptr [0x2e1b5c]
e9027: add      dword ptr [0x2e1b5c], 0x24
e902e: mov      dword ptr [edi], esi
e9030: add      edi, 4
e9033: mov      ebx, dword ptr [eax]
e9035: mov      dword ptr [esi], ebx
e9037: fld      dword ptr [edx + 4]
e903a: fsub     dword ptr [ecx + 4]
e903d: fmul     st(1)
e903f: fadd     dword ptr [ecx + 4]
e9042: fstp     dword ptr [esi + 4]
e9045: fld      dword ptr [edx + 0x14]
e9048: fsub     dword ptr [ecx + 0x14]
e904b: fmulp    st(1)
e904d: fadd     dword ptr [ecx + 0x14]
e9050: fstp     dword ptr [esi + 0x14]
e9053: fld      dword ptr [eax]
e9055: fsub     dword ptr [ecx]
e9057: fmul     dword ptr [ecx + 0xc]
e905a: fld      dword ptr [edx]
e905c: fsub     dword ptr [eax]
e905e: fmul     dword ptr [edx + 0xc]
e9061: fadd     st(1)
e9063: fdivp    st(1)
e9065: fld      dword ptr [edx + 0xc]
e9068: fsub     dword ptr [ecx + 0xc]
e906b: fmul     st(1)
e906d: fadd     dword ptr [ecx + 0xc]
e9070: fstp     dword ptr [esi + 0xc]
e9073: fld      dword ptr [edx + 0x18]
e9076: fsub     dword ptr [ecx + 0x18]
e9079: fmul     st(1)
e907b: fadd     dword ptr [ecx + 0x18]
e907e: fstp     dword ptr [esi + 0x18]
e9081: fstp     st(0)
e9083: pop      esi
e9084: pop      ebx
e9085: ret      
e9086: fld      dword ptr [eax]
e9088: fsub     dword ptr [ecx + 4]
e908b: fld      dword ptr [edx + 4]
e908e: fsub     dword ptr [ecx + 4]
e9091: fdivp    st(1)
e9093: push     ebx
e9094: push     esi
e9095: mov      esi, dword ptr [0x2e1b5c]
e909b: add      dword ptr [0x2e1b5c], 0x24
e90a2: mov      dword ptr [edi], esi
e90a4: add      edi, 4
e90a7: mov      ebx, dword ptr [eax]
e90a9: mov      dword ptr [esi + 4], ebx
e90ac: fld      dword ptr [edx]
e90ae: fsub     dword ptr [ecx]
e90b0: fmul     st(1)
e90b2: fadd     dword ptr [ecx]
e90b4: fstp     dword ptr [esi]
e90b6: fld      dword ptr [edx + 0x14]
e90b9: fsub     dword ptr [ecx + 0x14]
e90bc: fmulp    st(1)
e90be: fadd     dword ptr [ecx + 0x14]
e90c1: fstp     dword ptr [esi + 0x14]
e90c4: fld      dword ptr [eax]
e90c6: fsub     dword ptr [ecx + 4]
e90c9: fmul     dword ptr [ecx + 0xc]
e90cc: fld      dword ptr [edx + 4]
e90cf: fsub     dword ptr [eax]
e90d1: fmul     dword ptr [edx + 0xc]
e90d4: fadd     st(1)
e90d6: fdivp    st(1)
e90d8: fld      dword ptr [edx + 0xc]
e90db: fsub     dword ptr [ecx + 0xc]
e90de: fmul     st(1)
e90e0: fadd     dword ptr [ecx + 0xc]
e90e3: fstp     dword ptr [esi + 0xc]
e90e6: fld      dword ptr [edx + 0x18]
e90e9: fsub     dword ptr [ecx + 0x18]
e90ec: fmul     st(1)
e90ee: fadd     dword ptr [ecx + 0x18]
e90f1: fstp     dword ptr [esi + 0x18]
e90f4: fstp     st(0)
e90f6: pop      esi
e90f7: pop      ebx
e90f8: ret      
e90f9: mov      ebp, eax
e90fb: mov      dword ptr [0x2e1b5c], 0x2e1b60
e9105: mov      edx, dword ptr [esi]
e9107: mov      dword ptr [esi + ebp*4], edx
e910a: mov      edi, 0x2e1d10
e910f: push     edi
e9110: mov      ecx, dword ptr [esi]
e9112: mov      eax, dword ptr [ecx]
e9114: mov      edx, dword ptr [esi + 4]
e9117: cmp      eax, dword ptr [0x18556c]
e911d: mov      ebx, dword ptr [edx]
e911f: ja       0xe9157
e9121: mov      dword ptr [edi], ecx
e9123: add      edi, 4
e9126: cmp      ebx, dword ptr [0x18556c]
e912c: ja       0xe913d
e912e: mov      eax, ebx
e9130: mov      ecx, edx
e9132: add      esi, 4
e9135: dec      ebp
e9136: jne      0xe9114
e9138: jmp      0xe91bd
e913d: jl       0xe914b
e913f: mov      eax, 0x18556c
e9144: call     0xe928f
e9149: jmp      0xe91af
e914b: mov      eax, 0x18bafc
e9150: call     0xe928f
e9155: jmp      0xe91af
e9157: cmp      ebx, dword ptr [0x18556c]
e915d: ja       0xe917b
e915f: test     eax, eax
e9161: jl       0xe916f
e9163: mov      eax, 0x18556c
e9168: call     0xe928f
e916d: jmp      0xe91af
e916f: mov      eax, 0x18bafc
e9174: call     0xe928f
e9179: jmp      0xe91af
e917b: jl       0xe9197
e917d: test     eax, eax
e917f: jge      0xe91af
e9181: mov      eax, 0x18bafc
e9186: call     0xe928f
e918b: mov      eax, 0x18556c
e9190: call     0xe928f
e9195: jmp      0xe91af
e9197: test     eax, eax
e9199: jl       0xe91af
e919b: mov      eax, 0x18556c
e91a0: call     0xe928f
e91a5: mov      eax, 0x18bafc
e91aa: call     0xe928f
e91af: mov      eax, ebx
e91b1: mov      ecx, edx
e91b3: add      esi, 4
e91b6: dec      ebp
e91b7: jne      0xe9114
e91bd: pop      esi
e91be: mov      ebp, edi
e91c0: sub      ebp, esi
e91c2: jle      0xe928c
e91c8: sar      ebp, 2
e91cb: mov      edx, dword ptr [esi]
e91cd: mov      dword ptr [esi + ebp*4], edx
e91d0: add      edi, 4
e91d3: push     edi
e91d4: mov      ecx, dword ptr [esi]
e91d6: mov      eax, dword ptr [ecx + 4]
e91d9: mov      edx, dword ptr [esi + 4]
e91dc: cmp      eax, dword ptr [0x185570]
e91e2: mov      ebx, dword ptr [edx + 4]
e91e5: ja       0xe921d
e91e7: mov      dword ptr [edi], ecx
e91e9: add      edi, 4
e91ec: cmp      ebx, dword ptr [0x185570]
e91f2: ja       0xe9203
e91f4: mov      eax, ebx
e91f6: mov      ecx, edx
e91f8: add      esi, 4
e91fb: dec      ebp
e91fc: jne      0xe91d9
e91fe: jmp      0xe9283
e9203: jl       0xe9211
e9205: mov      eax, 0x185570
e920a: call     0xe930e
e920f: jmp      0xe9275
e9211: mov      eax, 0x18bafc
e9216: call     0xe930e
e921b: jmp      0xe9275
e921d: cmp      ebx, dword ptr [0x185570]
e9223: ja       0xe9241
e9225: test     eax, eax
e9227: jl       0xe9235
e9229: mov      eax, 0x185570
e922e: call     0xe930e
e9233: jmp      0xe9275
e9235: mov      eax, 0x18bafc
e923a: call     0xe930e
e923f: jmp      0xe9275
e9241: jl       0xe925d
e9243: test     eax, eax
e9245: jge      0xe9275
e9247: mov      eax, 0x18bafc
e924c: call     0xe930e
e9251: mov      eax, 0x185570
e9256: call     0xe930e
e925b: jmp      0xe9275
e925d: test     eax, eax
e925f: jl       0xe9275
e9261: mov      eax, 0x185570
e9266: call     0xe930e
e926b: mov      eax, 0x18bafc
e9270: call     0xe930e
e9275: mov      eax, ebx
e9277: mov      ecx, edx
e9279: add      esi, 4
e927c: dec      ebp
e927d: jne      0xe91d9
e9283: pop      esi
e9284: mov      eax, edi
e9286: sub      eax, esi
e9288: sar      eax, 2
e928b: ret      
e928c: sub      eax, eax
e928e: ret      
e928f: fld      dword ptr [eax]
e9291: fsub     dword ptr [ecx]
e9293: fld      dword ptr [edx]
e9295: fsub     dword ptr [ecx]
e9297: fdivp    st(1)
e9299: push     ebx
e929a: push     esi
e929b: mov      esi, dword ptr [0x2e1b5c]
e92a1: add      dword ptr [0x2e1b5c], 0x24
e92a8: mov      dword ptr [edi], esi
e92aa: add      edi, 4
e92ad: mov      ebx, dword ptr [eax]
e92af: mov      dword ptr [esi], ebx
e92b1: fld      dword ptr [edx + 4]
e92b4: fsub     dword ptr [ecx + 4]
e92b7: fmul     st(1)
e92b9: fadd     dword ptr [ecx + 4]
e92bc: fstp     dword ptr [esi + 4]
e92bf: fld      dword ptr [edx + 0x14]
e92c2: fsub     dword ptr [ecx + 0x14]
e92c5: fmulp    st(1)
e92c7: fadd     dword ptr [ecx + 0x14]
e92ca: fstp     dword ptr [esi + 0x14]
e92cd: fld      dword ptr [eax]
e92cf: fsub     dword ptr [ecx]
e92d1: fmul     dword ptr [ecx + 0xc]
e92d4: fld      dword ptr [edx]
e92d6: fsub     dword ptr [eax]
e92d8: fmul     dword ptr [edx + 0xc]
e92db: fadd     st(1)
e92dd: fdivp    st(1)
e92df: fld      dword ptr [edx + 0xc]
e92e2: fsub     dword ptr [ecx + 0xc]
e92e5: fmul     st(1)
e92e7: fadd     dword ptr [ecx + 0xc]
e92ea: fstp     dword ptr [esi + 0xc]
e92ed: fld      dword ptr [edx + 0x18]
e92f0: fsub     dword ptr [ecx + 0x18]
e92f3: fmul     st(1)
e92f5: fadd     dword ptr [ecx + 0x18]
e92f8: fstp     dword ptr [esi + 0x18]
e92fb: fld      dword ptr [edx + 0x1c]
e92fe: fsub     dword ptr [ecx + 0x1c]
e9301: fmul     st(1)
e9303: fadd     dword ptr [ecx + 0x1c]
e9306: fstp     dword ptr [esi + 0x1c]
e9309: fstp     st(0)
e930b: pop      esi
e930c: pop      ebx
e930d: ret      
e930e: fld      dword ptr [eax]
e9310: fsub     dword ptr [ecx + 4]
e9313: fld      dword ptr [edx + 4]
e9316: fsub     dword ptr [ecx + 4]
e9319: fdivp    st(1)
e931b: push     ebx
e931c: push     esi
e931d: mov      esi, dword ptr [0x2e1b5c]
e9323: add      dword ptr [0x2e1b5c], 0x24
e932a: mov      dword ptr [edi], esi
e932c: add      edi, 4
e932f: mov      ebx, dword ptr [eax]
e9331: mov      dword ptr [esi + 4], ebx
e9334: fld      dword ptr [edx]
e9336: fsub     dword ptr [ecx]
e9338: fmul     st(1)
e933a: fadd     dword ptr [ecx]
e933c: fstp     dword ptr [esi]
e933e: fld      dword ptr [edx + 0x14]
e9341: fsub     dword ptr [ecx + 0x14]
e9344: fmulp    st(1)
e9346: fadd     dword ptr [ecx + 0x14]
e9349: fstp     dword ptr [esi + 0x14]
e934c: fld      dword ptr [eax]
e934e: fsub     dword ptr [ecx + 4]
e9351: fmul     dword ptr [ecx + 0xc]
e9354: fld      dword ptr [edx + 4]
e9357: fsub     dword ptr [eax]
e9359: fmul     dword ptr [edx + 0xc]
e935c: fadd     st(1)
e935e: fdivp    st(1)
e9360: fld      dword ptr [edx + 0xc]
e9363: fsub     dword ptr [ecx + 0xc]
e9366: fmul     st(1)
e9368: fadd     dword ptr [ecx + 0xc]
e936b: fstp     dword ptr [esi + 0xc]
e936e: fld      dword ptr [edx + 0x18]
e9371: fsub     dword ptr [ecx + 0x18]
e9374: fmul     st(1)
e9376: fadd     dword ptr [ecx + 0x18]
e9379: fstp     dword ptr [esi + 0x18]
e937c: fld      dword ptr [edx + 0x1c]
e937f: fsub     dword ptr [ecx + 0x1c]
e9382: fmul     st(1)
e9384: fadd     dword ptr [ecx + 0x1c]
e9387: fstp     dword ptr [esi + 0x1c]
e938a: fstp     st(0)
e938c: pop      esi
e938d: pop      ebx
e938e: ret      
e938f: mov      eax, dword ptr [0x185574]
e9394: cmp      dword ptr [esi + 4], eax
e9397: jle      0xe9645
e939d: fild     dword ptr [esi + 4]
e93a0: fld1     
e93a2: fdivrp   st(1)
e93a4: fst      dword ptr [0x2e1f64]
e93aa: fmul     dword ptr [0x185578]
e93b0: fild     dword ptr [esi + 0xc]
e93b3: fmul     dword ptr [0x18bb00]
e93b9: fild     dword ptr [esi + 0x10]
e93bc: fmul     dword ptr [0x18bb00]
e93c2: fild     dword ptr [esi]
e93c4: fsub     st(2)
e93c6: fmul     st(3)
e93c8: fadd     dword ptr [0x18555c]
e93ce: mov      eax, dword ptr [0x18556c]
e93d3: fstp     dword ptr [0x2e1f50]
e93d9: cmp      dword ptr [0x2e1f50], eax
e93df: jg       0xe963f
e93e5: fild     dword ptr [esi + 8]
e93e8: fadd     st(1)
e93ea: fmul     st(3)
e93ec: fsubr    dword ptr [0x185560]
e93f2: mov      eax, dword ptr [0x185570]
e93f7: fstp     dword ptr [0x2e1f54]
e93fd: cmp      dword ptr [0x2e1f54], eax
e9403: jg       0xe963f
e9409: fild     dword ptr [esi]
e940b: fadd     st(2)
e940d: fmul     st(3)
e940f: fadd     dword ptr [0x18555c]
e9415: fstp     dword ptr [0x2e1f98]
e941b: cmp      dword ptr [0x2e1f98], 0
e9422: jl       0xe963f
e9428: fild     dword ptr [esi + 8]
e942b: fsub     st(1)
e942d: fmul     st(3)
e942f: fsubr    dword ptr [0x185560]
e9435: fstp     dword ptr [0x2e1f9c]
e943b: cmp      dword ptr [0x2e1f9c], 0
e9442: jl       0xe963f
e9448: mov      eax, dword ptr [0x2e1f50]
e944d: mov      dword ptr [0x2e1fbc], eax
e9452: mov      eax, dword ptr [0x2e1f98]
e9457: mov      dword ptr [0x2e1f74], eax
e945c: mov      eax, dword ptr [0x2e1f54]
e9461: mov      dword ptr [0x2e1f78], eax
e9466: mov      eax, dword ptr [0x2e1f9c]
e946b: mov      dword ptr [0x2e1fc0], eax
e9470: mov      eax, dword ptr [esi + 0x14]
e9473: add      eax, 0x3800000
e9478: mov      dword ptr [0x2e1f68], eax
e947d: mov      dword ptr [0x2e1fd4], eax
e9482: mov      eax, dword ptr [esi + 0x1c]
e9485: add      eax, 0x3800000
e948a: mov      dword ptr [0x2e1f8c], eax
e948f: mov      dword ptr [0x2e1fb0], eax
e9494: mov      eax, dword ptr [esi + 0x18]
e9497: add      eax, 0x3800000
e949c: mov      dword ptr [0x2e1f6c], eax
e94a1: mov      dword ptr [0x2e1f90], eax
e94a6: mov      eax, dword ptr [esi + 0x20]
e94a9: add      eax, 0x3800000
e94ae: mov      dword ptr [0x2e1fd8], eax
e94b3: mov      dword ptr [0x2e1fb4], eax
e94b8: cmp      dword ptr [0x2e1f50], 0
e94bf: jge      0xe950b
e94c1: fldz     
e94c3: fsub     dword ptr [0x2e1f50]
e94c9: fld      dword ptr [0x2e1f98]
e94cf: fsub     dword ptr [0x2e1f50]
e94d5: fdivp    st(1)
e94d7: mov      dword ptr [0x2e1f50], 0
e94e1: mov      dword ptr [0x2e1fbc], 0
e94eb: fld      dword ptr [0x2e1fb0]
e94f1: fsub     dword ptr [0x2e1f68]
e94f7: fmulp    st(1)
e94f9: fadd     dword ptr [0x2e1f68]
e94ff: fst      dword ptr [0x2e1f68]
e9505: fstp     dword ptr [0x2e1fd4]
e950b: cmp      dword ptr [0x2e1f54], 0
e9512: jge      0xe955e
e9514: fldz     
e9516: fsub     dword ptr [0x2e1f54]
e951c: fld      dword ptr [0x2e1f9c]
e9522: fsub     dword ptr [0x2e1f54]
e9528: fdivp    st(1)
e952a: mov      dword ptr [0x2e1f54], 0
e9534: mov      dword ptr [0x2e1f78], 0
e953e: fld      dword ptr [0x2e1fb4]
e9544: fsub     dword ptr [0x2e1f6c]
e954a: fmulp    st(1)
e954c: fadd     dword ptr [0x2e1f6c]
e9552: fst      dword ptr [0x2e1f6c]
e9558: fstp     dword ptr [0x2e1f90]
e955e: mov      eax, dword ptr [0x18556c]
e9563: cmp      dword ptr [0x2e1f74], eax
e9569: jle      0xe95af
e956b: fld      dword ptr [0x18556c]
e9571: fsub     dword ptr [0x2e1f50]
e9577: fld      dword ptr [0x2e1f98]
e957d: fsub     dword ptr [0x2e1f50]
e9583: fdivp    st(1)
e9585: mov      dword ptr [0x2e1f74], eax
e958a: mov      dword ptr [0x2e1f98], eax
e958f: fld      dword ptr [0x2e1fb0]
e9595: fsub     dword ptr [0x2e1f68]
e959b: fmulp    st(1)
e959d: fadd     dword ptr [0x2e1f68]
e95a3: fst      dword ptr [0x2e1f8c]
e95a9: fstp     dword ptr [0x2e1fb0]
e95af: mov      eax, dword ptr [0x185570]
e95b4: cmp      dword ptr [0x2e1f9c], eax
e95ba: jle      0xe9600
e95bc: fld      dword ptr [0x185570]
e95c2: fsub     dword ptr [0x2e1f54]
e95c8: fld      dword ptr [0x2e1f9c]
e95ce: fsub     dword ptr [0x2e1f54]
e95d4: fdivp    st(1)
e95d6: mov      dword ptr [0x2e1f9c], eax
e95db: mov      dword ptr [0x2e1fc0], eax
e95e0: fld      dword ptr [0x2e1fb4]
e95e6: fsub     dword ptr [0x2e1f6c]
e95ec: fmulp    st(1)
e95ee: fadd     dword ptr [0x2e1f6c]
e95f4: fst      dword ptr [0x2e1fd8]
e95fa: fstp     dword ptr [0x2e1fb4]
e9600: fild     dword ptr [esi + 4]
e9603: fild     dword ptr [esi + 0xc]
e9606: fmul     dword ptr [0x18bb04]
e960c: fsubp    st(1)
e960e: fld1     
e9610: fdivrp   st(1)
e9612: fstp     dword ptr [0x2e1f64]
e9618: mov      eax, dword ptr [0x2e1f64]
e961d: mov      dword ptr [0x2e1f88], eax
e9622: mov      dword ptr [0x2e1fac], eax
e9627: mov      dword ptr [0x2e1fd0], eax
e962c: fstp     st(0)
e962e: fstp     st(0)
e9630: fstp     st(0)
e9632: mov      esi, 0x18bb08
e9637: mov      eax, 4
e963c: test     eax, eax
e963e: ret      
e963f: fstp     st(0)
e9641: fstp     st(0)
e9643: fstp     st(0)
e9645: or       eax, 0xffffffff
e9648: ret      
