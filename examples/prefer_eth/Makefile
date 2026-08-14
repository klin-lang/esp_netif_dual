# ESP32-S3 dual netif prefer-ETH via esp_netif_dual (after Wi‑Fi+ETH IP).
KLIN ?= klin
IDF_PY ?= idf.py

.PHONY: all emit build flash monitor clean

all: build

emit: out/prefer.c

out/prefer.c out/prefer.link: prefer.kl $(wildcard ../../esp_netif_dual/*)
	@mkdir -p out
	@case "$(KLIN)" in \
	  *.dart) dart run "$(KLIN)" --emit-c prefer.kl ;; \
	  *) "$(KLIN)" --emit-c prefer.kl ;; \
	esac
	@sed -i 's/^int main(void)/static int klin_unused_main(void)/' out/prefer.c

build: emit
	@test -n "$$IDF_PATH" || (echo "IDF_PATH not set" >&2; exit 1)
	$(IDF_PY) set-target esp32s3
	$(IDF_PY) build

flash: build
	$(IDF_PY) flash

monitor:
	$(IDF_PY) monitor

clean:
	rm -rf out build
	-$(IDF_PY) fullclean 2>/dev/null || true
