# Maintainer: ARTEMKA-bit-blip
# Local-checkout recipe for https://github.com/ARTEMKA-bit-blip/Win-Mascot
pkgname=win-mascot
pkgver=0.2.0
pkgrel=1
pkgdesc='Native C++ window-opening mascot for KDE Plasma Wayland'
arch=('x86_64')
url='https://github.com/ARTEMKA-bit-blip/Win-Mascot'
license=('MIT' 'CC0-1.0')
depends=('kwin' 'qt6-base>=6.11' 'qt6-declarative>=6.11' 'kconfig' 'kcoreaddons' 'kwindowsystem' 'qt6-tools' 'kpackage' 'python')
makedepends=('cmake>=3.27' 'ninja' 'extra-cmake-modules' 'vulkan-headers' 'pkgconf')
options=('!debug')

# The checkout has a real src/ directory. Never let makepkg clean or overwrite it.
# This is evaluated before makepkg computes its srcdir/pkgdir paths.
if [[ ${BUILDDIR:-$startdir} -ef $startdir ]]; then
    BUILDDIR="$startdir/pkg/makepkg"
fi

_local_files=(
    'CMakeLists.txt'
    'CMakePresets.json'
    'LICENSE'
    'README.md'
    'CREDITS.md'
    'src/testing/switcher_probe.cpp'
    'src/winmascot.cpp'
    'package/main.qml.in'
    'package/main.xml'
    'package/metadata.json.in'
    'tools/test-kwin.sh'
    'tools/test_session.py'
    'tools/test_switching.py'
    'tools/validate_assets.py'
    'tools/win-mascotctl.in'
    'assets/default/CC0-1.0.txt'
    'assets/default/SPRITES.md'
    'assets/default/frame_000.png'
    'assets/default/frame_001.png'
    'assets/default/frame_002.png'
    'assets/default/frame_003.png'
    'assets/default/frame_004.png'
    'assets/default/frame_005.png'
    'assets/default/frame_006.png'
    'assets/default/frame_007.png'
    'assets/default/frame_008.png'
    'assets/default/frame_009.png'
    'assets/default/frame_010.png'
    'assets/default/frame_011.png'
    'assets/default/frame_012.png'
    'assets/default/frame_013.png'
    'assets/default/frame_014.png'
    'assets/default/frame_015.png'
    'assets/default/frame_016.png'
    'assets/default/frame_017.png'
    'assets/default/frame_018.png'
    'assets/default/frame_019.png'
    'assets/default/frame_020.png'
    'assets/default/frame_021.png'
    'assets/default/frame_022.png'
    'assets/default/frame_023.png'
    'assets/default/frame_024.png'
    'assets/default/frame_025.png'
    'assets/default/frame_026.png'
    'assets/default/frame_027.png'
    'assets/default/frame_028.png'
    'assets/default/frame_029.png'
    'assets/default/frame_030.png'
    'assets/default/frame_031.png'
    'assets/default/frame_032.png'
    'assets/default/frame_033.png'
    'assets/default/frame_034.png'
    'assets/default/frame_035.png'
    'assets/default/frame_036.png'
    'assets/default/frame_037.png'
    'assets/default/frame_038.png'
    'assets/default/frame_039.png'
    'assets/default/frame_040.png'
    'assets/default/frame_041.png'
    'assets/default/frame_042.png'
    'assets/default/frame_043.png'
    'assets/default/frame_044.png'
    'assets/default/frame_045.png'
    'assets/default/frame_046.png'
    'assets/preview/default-pack.png'
 )
# Local checkout inputs are verified in prepare(), then copied into staging.
# makepkg flattens local source entries and cannot preserve this directory tree.
source=()
sha256sums=()
_local_sha256sums=(
    '9ae0a73a254b73d3da73e76adb3c21ca622f76931b94e53d800b182cfee9c7fd'
    '7b912c9e4b0b3d0113ea72f6af22d749aa91e885e089e609b5fe5109a87ed3dd'
    '3746d4a916e97c7e960d4859addcfed083acdf27bd9ee6ca2a2bbcc178cb8bcc'
    '5ae9a0c6d0f61bea9dc36d752e0f45fec5403c7f3226850dc6f97998cb9e226f'
    'd17885704add5337198a71875a4581ef53bed47f3ccc6b249315333b273aeefc'
    'fa697ad3830f886d5816a62805aa15ab8a2f51ae4a185751254ff05f1514be50'
    '6ec13efccc1f3bc50c57a6bf325f01a6446b8b8040639b8a076422602f0f86c4'
    '20c18ac687029417ee78cb06babadfbbd23c8e655b40579e3efac3061515c93c'
    '7b7ae6fc14f8fd032b62464e0972910b9dbf72542ce1d37c3103e38c33cda9c4'
    '8f336f473c0c56b938c969db8f58e4d3da1a1686a4742a2e2292bce8a8eb0463'
    '89e0e164e9682d26c46891db61db106ca6b2b6967fd04cf681f2af0856f370bd'
    'ff90f59648a7411b094dc7ec6314a611afe0bd35316ee678de5985fb986713fa'
    '3c3f33a3b96968469ac141c11919ad728b10aada18abce5644e703f004683081'
    '78635e9f2f3400b825d256deb3a90f09c3b1d2fa8b4820f28cfe38b1a69079f1'
    '600a3e3b71d464858d06157ea9221c375884c67edb62d55d7b18ef8eeacdf76c'
    'a2010f343487d3f7618affe54f789f5487602331c0a8d03f49e9a7c547cf0499'
    'd95f2575364cab2e124214512fa47757a1b02cae31bc257b0f26db62b873c670'
    '4e550e3deb524905d81a1cf621809c2a23d24a3bea2f4365c0d7f4ed15b01c13'
    'b037f77b08a9fd837a7a392e441eb2f0432f09dc666716e63465107a6d1d378b'
    '11c8db518a6a39f4125b4718547f325b44c7c721bcb76f87fcfe7f82b2b227b7'
    'a7e02ffb8a538191c16c443958ec9c411a434f1040544b3c95e42ea0c3b10982'
    'c7bc8f495c1edffe378d6f60d7220f958d6a64d445c447dfa2cb8a4bd633eb0f'
    'b2345c51422af4203a0d52a510d433259d5a680021c8a1014f7d7774e9fd7181'
    '1b60527dadb814d58acc6250554bb30bde9338dab91be14267e0217c2adb5fb2'
    'b2aadd02018788f270358b7e8f205e6336e66d63e4b991858af520d85c8fde81'
    '4f555f711a86df966c4d5cb11f7dd5df2bdba10de5e67976d6f2f60994d4c215'
    'c82eb9b1ca8bf0ff4bcbf339e21222d0c9b4465aa4dbaea7c88320b51882d014'
    '3a414ece9d46d76ebd99a7a8d8e631dd7a12387337e11df7b56ccbf87958e698'
    '186eaa9bc960e80fcb1234b25f8d3407b4207c0e3d159c59bace9dee7936dce6'
    'c2de8a1ac0af93874b0806ea37a308fde9633639a885f6c4b0497718a4933b16'
    'f58e7e9e1c322df32e1feaefc7ba723a1b2c35c29b25fa2253c3dccdd2aa2d72'
    '3c3f27f21867c4bc4838657ccbd2393248aa8434617f3832a0cb71d99886e3ff'
    '0d35b9e3cf324ca7878f8a18c552b9e78ebcda32084b82fb85193901187aa215'
    'd3bafbf2f4631bde4d0e9ecbf37a66560e6bf1ee9ec5b7303bf93a4ca4c3e87a'
    'e8c5448ea30807b2180080cb000ed23c04de549b634ae0a4d8585ed0660acb4c'
    'fae935c1d4a2148b1b35499d2d28d3f4c2e67b17303afd6d1848473652bf0cf8'
    '4558abf949ec2a3f518b3d9fc00499f8fff43a44262d323f61201132017c1ab4'
    '3bf6653b6c747fca2b52f53dcfa180b6f0a668bff823fbcf5ee71feb779d7591'
    'cb997c19764d3063b1ddbfde3eb62b48a87964d2372af5685f0ae93b6c74cad0'
    '9f95a60dab0d9fc83ed61475bf8b361239b562aeba952bbbfbd89661600f59f6'
    '9f95a60dab0d9fc83ed61475bf8b361239b562aeba952bbbfbd89661600f59f6'
    '4f96f3871ad0d3a84ab74d4b4509427f4f82b2ce2d29edfbf525b283235e8c78'
    '203a055c4ce6ea848beea335101f39ce960a5b1307f2fc30931e1880a694e9a0'
    'b8182e881daa3c7a946087975cf683e8fe562bc0beb75fe54d8645d127975000'
    '7d339af451260a16b6abf161ff4a447e6c78a72757e7f58647ef8edc411d776e'
    '8daf95ad0d108643304112d0335c72f965d18cbd3d5a6bde23acfbf646c7b95d'
    '8daf95ad0d108643304112d0335c72f965d18cbd3d5a6bde23acfbf646c7b95d'
    '56a29d7ae6f21fabb8aecad55c6d9ed356fa6c7e00332c86fc9c7b4287e49187'
    '56a29d7ae6f21fabb8aecad55c6d9ed356fa6c7e00332c86fc9c7b4287e49187'
    '6b88b5d119d274c669ed3da0cf3ab3d1bb2821a1d98711396eb1a06632a8f6d2'
    '6b88b5d119d274c669ed3da0cf3ab3d1bb2821a1d98711396eb1a06632a8f6d2'
    '1a99ccff89a3a64850e146fad2fc8e2f998ef854a99b46bfe2879acf7fd2d8b4'
    '112a0f3543e3853916ff23be2afb406aa5ea197c55d079fa2ea92b62f0405100'
    '121cfe39bdde43deb4e4a9c8ebfc6c4cb8cdd4d5e4c9b7311ab6122536e3d77f'
    'eb90f79bb475eb59f08c04e47d1867d6af15211679852d79e4025e6c0b1dc3f9'
    '13a103e2f29bcb3256e2e9fcfbdef31a58a000a2910267c68b382bc504e5d3ce'
    '561f7293cb5313d4e4fcb93258853924fc15609e76bf25cd04d52f4746d40e21'
    '074c2692045a9ef6e36c21bfb27eba72e03818ae23568c734656f5281a7c0aad'
    '004c1fdbac950bca7e77bb12b56c0c598988a87868b489412f7b1d685d808965'
    'a57d2ab8ea2f14bf4d7a994058cbeaacc8efa3d994f4afc3cceaf11dd39d99da'
    'cd9fc67ad9031d9901a3b1359ccc31a63d4f74cf92fd826bfbeb2d6bd479f3ba'
    '3ef4f51ad7076603a46f0033aafeabc5f87c97ff401131331e814b53fcd490b3'
    'bf4ff59d81f88cce8033ebb6cc865c1eef81bda2107090028ce6e924772ec8b6'
    'ddc614fbacd2bd711d465f05f81bb4ab690732f44edc483581fcc59334228e78'
    '31d37deb9547723d33705bba058b7ceb70a30b6286e5652caf46a70365e5b7a0'
 )

prepare() {
    local file index=0 actual
    for file in "${_local_files[@]}"; do
        actual=$(sha256sum "$startdir/$file") || return 1
        if [[ ${actual%% *} != "${_local_sha256sums[index]}" ]]; then
            printf 'Checksum mismatch: %s\n' "$file" >&2
            return 1
        fi
        install -Dm644 "$startdir/$file" "$srcdir/$pkgname/$file" || return 1
        index=$((index + 1))
    done
}

build() {
    cmake -S "$srcdir/$pkgname" -B "$srcdir/build" -G Ninja \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr \
        -DBUILD_TESTING=ON
    cmake --build "$srcdir/build" --parallel 2
}

check() {
    ctest --test-dir "$srcdir/build" --output-on-failure
}

package() {
    # Pin the native plug-in to the exact upstream KWin version it was built for.
    local built_kwin
    read -r built_kwin < "$srcdir/build/kwin-version.txt"
    depends[0]="kwin=$built_kwin"
    DESTDIR="$pkgdir" cmake --install "$srcdir/build"
}
