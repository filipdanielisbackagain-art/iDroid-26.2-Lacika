.DEFAULT_GOAL := help

.PHONY: help check-env fetch-xnu test-hanoip-fdt

help:
	@echo "iDroid-26.2-Lacika development helpers"
	@echo ""
	@echo "  make check-env       Check the current host for basic research tools"
	@echo "  make fetch-xnu       Fetch upstream Apple XNU into third_party/xnu"
	@echo "  make test-hanoip-fdt Run host tests for the FDT header validator"
	@echo ""
	@echo "These helpers do not build XNU or produce a bootable device image."

check-env:
	@bash scripts/check-arm64-env.sh

fetch-xnu:
	@bash scripts/fetch-xnu.sh

test-hanoip-fdt:
	@bash scripts/test-hanoip-fdt.sh
