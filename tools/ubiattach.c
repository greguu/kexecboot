/* Minimal ubiattach for kexecboot: ubiattach -m <mtd> [-d <ubi>] [-O <vid hdr offset>]
 * Uses the UBI_IOCATT ioctl on /dev/ubi_ctrl (same ABI as mtd-utils ubiattach). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <mtd/ubi-user.h>

static void mkctrl(void)
{
	char buf[32], *e;
	unsigned int ma, mi;
	int fd = open("/sys/class/misc/ubi_ctrl/dev", O_RDONLY);
	ssize_t n;

	if (fd < 0)
		return;
	n = read(fd, buf, sizeof(buf) - 1);
	close(fd);
	if (n <= 0)
		return;
	buf[n] = '\0';
	ma = strtoul(buf, &e, 10);
	if (*e != ':')
		return;
	mi = strtoul(e + 1, NULL, 10);
	mknod("/dev/ubi_ctrl", S_IFCHR | 0600, makedev(ma, mi));
}

int main(int argc, char **argv)
{
	struct ubi_attach_req req;
	int fd, i, r;

	memset(&req, 0, sizeof(req));
	req.ubi_num = UBI_DEV_NUM_AUTO;
	req.mtd_num = -1;
	for (i = 1; i + 1 < argc; i += 2) {
		if (!strcmp(argv[i], "-m"))
			req.mtd_num = atoi(argv[i + 1]);
		else if (!strcmp(argv[i], "-d"))
			req.ubi_num = atoi(argv[i + 1]);
		else if (!strncmp(argv[i], "-O", 2) && argv[i][2])
			{ req.vid_hdr_offset = atoi(argv[i] + 2); i--; }
		else if (!strcmp(argv[i], "-O"))
			req.vid_hdr_offset = atoi(argv[i + 1]);
	}
	if (req.mtd_num < 0) {
		fputs("usage: ubiattach -m <mtd> [-d <ubi>] [-O <offs>]\n", stderr);
		return 1;
	}
	fd = open("/dev/ubi_ctrl", O_RDONLY);
	if (fd < 0) {
		mkctrl();
		fd = open("/dev/ubi_ctrl", O_RDONLY);
	}
	if (fd < 0) {
		perror("ubiattach: /dev/ubi_ctrl");
		return 1;
	}
	r = ioctl(fd, UBI_IOCATT, &req);
	if (r < 0) {
		perror("ubiattach: UBI_IOCATT");
		return 1;
	}
	printf("UBI device number %d, mtd%d\n", req.ubi_num, req.mtd_num);
	return 0;
}
