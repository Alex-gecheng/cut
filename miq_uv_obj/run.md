cmake -S miq_uv_obj -B build-miq-uv \
  -DFETCHCONTENT_SOURCE_DIR_COMISO=/home/gcalex/gcalex/cut/CoMISo-master
cmake --build build-miq-uv


./build-miq-uv/miq_uv_obj data/bunny_10k.obj data/bunny_10k_uv.obj